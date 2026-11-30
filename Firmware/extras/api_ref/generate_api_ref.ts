import * as api_ref from "./api_ref";
import * as fs from "fs";
import * as path from "path";

type SourceLocation = { filePath: string; line: number };
type ApiRefDocBlock = SourceLocation & { lines: string[] };
type Directive = SourceLocation & { name: string; value: string };
type ParsedDocument =
    | { kind: "version"; location: SourceLocation; value: string }
    | { kind: "type"; location: SourceLocation; value: api_ref.ApiRefType }
    | { kind: "error"; location: SourceLocation; value: api_ref.ApiRefError }
    | {
        kind: "module";
        location: SourceLocation;
        value: api_ref.ApiRefModule["actions"][number];
        moduleName: string;
        moduleId: string;
    };

class ApiRefParseError extends Error {
    constructor(location: SourceLocation, message: string) {
        super(`${location.filePath}:${location.line}: ${message}`);
        this.name = "ApiRefParseError";
    }
}

const SOURCE_EXTENSIONS = new Set([
    ".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx",
]);
const EXCLUDED_DIRECTORIES = new Set([
    ".git", "build", "dist", "node_modules", ".pio", ".venv", "managed_components", "lib", "components",
]);

function log(message: string): void {
    console.log(`[api-ref] ${message}`);
}

function fail(location: SourceLocation, message: string): never {
    throw new ApiRefParseError(location, message);
}

function parseFilesRecursive(rootFolderPath: string, onFile: (filePath: string, contents: string) => void): number {
    if (!fs.existsSync(rootFolderPath) || !fs.statSync(rootFolderPath).isDirectory()) {
        throw new Error(`Root folder does not exist or is not a directory: ${rootFolderPath}`);
    }

    let fileCount = 0;
    function walk(directoryPath: string): void {
        const entries = fs.readdirSync(directoryPath, { withFileTypes: true });
        entries.sort((left, right) => left.name.localeCompare(right.name));

        for (const entry of entries) {
            const entryPath = path.join(directoryPath, entry.name);
            if (entry.isDirectory()) {
                if (!EXCLUDED_DIRECTORIES.has(entry.name)) {
                    walk(entryPath);
                }
                continue;
            }
            if (!entry.isFile() || !SOURCE_EXTENSIONS.has(path.extname(entry.name).toLowerCase())) {
                continue;
            }

            log(`Reading ${entryPath}`);
            onFile(entryPath, fs.readFileSync(entryPath, "utf-8"));
            fileCount++;
        }
    }

    walk(rootFolderPath);
    return fileCount;
}

function extractApiRefBlocks(filePath: string, contents: string): { blocks: ApiRefDocBlock[]; errors: string[] } {
    const lines = contents.split(/\r?\n/);
    const blocks: ApiRefDocBlock[] = [];
    const errors: string[] = [];
    const startPattern = /^\s*\/\*\*\s*<API_REF>\s*$/;

    for (let index = 0; index < lines.length; index++) {
        if (!startPattern.test(lines[index])) {
            continue;
        }

        const startLine = index + 1;
        log(`Found <API_REF> marker at ${filePath}:${startLine}`);
        let endIndex = index;
        while (endIndex < lines.length && !lines[endIndex].includes("*/")) {
            endIndex++;
        }
        if (endIndex === lines.length) {
            errors.push(`${filePath}:${startLine}: documentation block is missing its closing */`);
            break;
        }

        blocks.push({ filePath, line: startLine, lines: lines.slice(index + 1, endIndex) });
        index = endIndex;
    }
    return { blocks, errors };
}

function parseDirectives(block: ApiRefDocBlock): Directive[] {
    const directives: Directive[] = [];
    for (let index = 0; index < block.lines.length; index++) {
        let text = block.lines[index].trim();
        if (text.startsWith("*")) {
            text = text.slice(1).trim();
        }
        if (!text) {
            continue;
        }

        const match = /^@([A-Za-z][A-Za-z0-9_]*)\s*(.*)$/.exec(text);
        const location = { filePath: block.filePath, line: block.line + index + 1 };
        if (!match) {
            fail(location, `expected a documentation directive, found: ${text}`);
        }
        directives.push({ ...location, name: match[1], value: match[2].trim() });
    }
    return directives;
}

function checkDirectiveNames(
    directives: Directive[],
    allowed: Set<string>,
    ignored: Set<string>,
    warnings: string[],
): void {
    const warned = new Set<string>();
    for (const directive of directives) {
        if (allowed.has(directive.name)) {
            continue;
        }
        if (ignored.has(directive.name)) {
            if (!directive.value) {
                fail(directive, `@${directive.name} requires a value`);
            }
            if (!warned.has(directive.name)) {
                warnings.push(`${directive.filePath}:${directive.line}: @${directive.name} is recognized but is not stored in api_ref output`);
                warned.add(directive.name);
            }
            continue;
        }
        fail(directive, `unsupported directive @${directive.name}`);
    }
}

function getSingleDirective(
    block: ApiRefDocBlock,
    directives: Directive[],
    name: string,
    required: boolean,
): Directive | undefined {
    const matches = directives.filter((directive) => directive.name === name);
    if (matches.length > 1) {
        fail(matches[1], `@${name} may only appear once in a documentation block`);
    }
    if (required && matches.length === 0) {
        fail(block, `missing required @${name} directive`);
    }
    return matches[0];
}

function requireValue(directive: Directive): string {
    if (!directive.value) {
        fail(directive, `@${directive.name} requires a value`);
    }
    return directive.value;
}

function isValidImpl(value: string): value is api_ref.ApiRefModule["actions"][number]["impl"] {
    return value === "done" || value === "nope" || value === "todo";
}

function parseSingleNameAndDescription(directive: Directive): { name: string; desc: string } {
    const match = /^(\S+)\s+(.+)$/.exec(requireValue(directive));
    if (!match) {
        fail(directive, `expected a name followed by a description for @${directive.name}`);
    }
    return { name: match[1], desc: match[2].trim() };
}

function parseTypedNameAndDescription(directive: Directive): { name: string; type: string; desc: string } {
    const match = /^(\S+)\s+(\S+)\s+(.+)$/.exec(requireValue(directive));
    if (!match) {
        fail(directive, `expected a name, type, and description for @${directive.name}`);
    }
    // FIXME : Type check
    if (match[2].endsWith("_t")) console.warn(`WARNING ${directive.filePath}:${directive.line}: type "${match[2]}" ends with "_t", which is not recommended`);
    return { name: match[1], type: match[2], desc: match[3].trim() };
}

function parseHexHeader(directive: Directive, tag: string): { name: string; id: string } {
    const match = /^(\S+)\s+(0x[0-9A-Fa-f]+)$/.exec(requireValue(directive));
    if (!match) {
        fail(directive, `expected a name and hexadecimal ID for @${tag}`);
    }
    return { name: match[1], id: match[2] };
}

function parseTypeDoc(block: ApiRefDocBlock, directives: Directive[], warnings: string[]): ParsedDocument {
    checkDirectiveNames(directives, new Set(["type", "desc", "field", "value"]), new Set(["impl"]), warnings);
    for (const directive of directives.filter((item) => item.name === "impl")) {
        if (!isValidImpl(directive.value)) {
            fail(directive, `unsupported @impl value "${directive.value}"`);
        }
    }

    const typeDirective = getSingleDirective(block, directives, "type", true)!;
    const descDirective = getSingleDirective(block, directives, "desc", true)!;
    const name = requireValue(typeDirective);
    if (/\s/.test(name)) {
        fail(typeDirective, "@type expects a single type name");
    }

    const fields = directives.filter((directive) => directive.name === "field");
    const values = directives.filter((directive) => directive.name === "value");
    if (fields.length > 0 && values.length > 0) {
        fail(values[0], "a @type block cannot contain both @field and @value directives");
    }
    if (fields.length === 0 && values.length === 0) {
        fail(typeDirective, "a @type block must contain at least one @field or @value");
    }

    const desc = requireValue(descDirective);
    const value: api_ref.ApiRefType = fields.length > 0
        ? { type: "struct", name, desc, fields: fields.map(parseTypedNameAndDescription) }
        : { type: "enum", name, desc, values: values.map(parseSingleNameAndDescription) };
    return { kind: "type", location: block, value };
}

function parseErrorDoc(block: ApiRefDocBlock, directives: Directive[], warnings: string[]): ParsedDocument {
    checkDirectiveNames(
        directives,
        new Set(["error", "desc", "fix", "payload"]),
        new Set(["module", "submodule", "severity"]),
        warnings,
    );

    const header = getSingleDirective(block, directives, "error", true)!;
    const match = /^(0x[0-9A-Fa-f]{8})\s+(\S+)$/.exec(requireValue(header));
    if (!match) {
        fail(header, "expected @error 0xAABBCCDD ErrorName");
    }
    const desc = requireValue(getSingleDirective(block, directives, "desc", true)!);
    const fix = requireValue(getSingleDirective(block, directives, "fix", true)!);
    const payload = directives.filter((directive) => directive.name === "payload");
    return {
        kind: "error",
        location: block,
        value: {
            id: match[1],
            name: match[2],
            desc,
            fix,
            payload: payload.map(parseTypedNameAndDescription),
        },
    };
}

function parseModuleAction(block: ApiRefDocBlock, directives: Directive[], warnings: string[]): ParsedDocument {
    checkDirectiveNames(directives, new Set(["module", "action", "desc", "arg", "result", "impl"]), new Set(), warnings);

    const module = parseHexHeader(getSingleDirective(block, directives, "module", true)!, "module");
    const action = parseHexHeader(getSingleDirective(block, directives, "action", true)!, "action");
    const desc = requireValue(getSingleDirective(block, directives, "desc", true)!);
    const implDirective = getSingleDirective(block, directives, "impl", true)!;
    const impl = requireValue(implDirective);
    if (!isValidImpl(impl)) {
        fail(implDirective, `unsupported @impl value "${impl}" (expected done, nope, or todo)`);
    }

    return {
        kind: "module",
        location: block,
        moduleName: module.name,
        moduleId: module.id,
        value: {
            id: action.id,
            name: action.name,
            desc,
            impl,
            args: directives.filter((item) => item.name === "arg").map(parseTypedNameAndDescription),
            results: directives.filter((item) => item.name === "result").map(parseTypedNameAndDescription),
        },
    };
}

function parseVersionDoc(block: ApiRefDocBlock, directives: Directive[], warnings: string[]): ParsedDocument {
    checkDirectiveNames(directives, new Set(["version"]), new Set(), warnings);
    const directive = getSingleDirective(block, directives, "version", true)!;
    const version = requireValue(directive);
    if (!/^\d+\.\d+\.\d+$/.test(version)) {
        fail(directive, `invalid API version "${version}" (expected major.minor.patch)`);
    }
    return { kind: "version", location: block, value: version };
}

function parseDocBlock(block: ApiRefDocBlock, warnings: string[]): ParsedDocument {
    const directives = parseDirectives(block);
    const rootTags = directives.filter((directive) => ["version", "type", "error", "module"].indexOf(directive.name) !== -1);
    if (rootTags.length !== 1) {
        fail(block, `expected exactly one root directive (@version, @type, @error, or @module), found ${rootTags.length}`);
    }

    switch (rootTags[0].name) {
        case "version":
            log(`Parsing @version block at ${block.filePath}:${block.line}`);
            return parseVersionDoc(block, directives, warnings);
        case "type":
            log(`Parsing @type block at ${block.filePath}:${block.line}`);
            return parseTypeDoc(block, directives, warnings);
        case "error":
            log(`Parsing @error block at ${block.filePath}:${block.line}`);
            return parseErrorDoc(block, directives, warnings);
        case "module":
            log(`Parsing @module block at ${block.filePath}:${block.line}`);
            return parseModuleAction(block, directives, warnings);
        default:
            fail(rootTags[0], `unsupported root directive @${rootTags[0].name}`);
    }
}

function parseApiRefDocs(rootFolderPath: string): { data: api_ref.ApiRefData; blockCount: number } {
    const data: Omit<api_ref.ApiRefData, "version"> = { types: [], errors: [], modules: [] };
    const errors: string[] = [];
    const warnings: string[] = [];
    const moduleById = new Map<string, api_ref.ApiRefModule>();
    let version: string | undefined;
    let blockCount = 0;

    const fileCount = parseFilesRecursive(rootFolderPath, (filePath, contents) => {
        const extraction = extractApiRefBlocks(filePath, contents);
        errors.push(...extraction.errors);
        blockCount += extraction.blocks.length;

        for (const block of extraction.blocks) {
            try {
                const parsed = parseDocBlock(block, warnings);
                switch (parsed.kind) {
                    case "version":
                        if (version !== undefined) {
                            fail(parsed.location, `API version was already declared as "${version}"`);
                        }
                        version = parsed.value;
                        log(`Parsed API version ${version}`);
                        break;
                    case "type":
                        data.types.push(parsed.value);
                        log(`Parsed ${parsed.value.type} "${parsed.value.name}"`);
                        break;
                    case "error":
                        data.errors.push(parsed.value);
                        log(`Parsed error "${parsed.value.name}" (${parsed.value.id})`);
                        break;
                    case "module": {
                        let module = moduleById.get(parsed.moduleId);
                        if (!module) {
                            module = { id: parsed.moduleId, name: parsed.moduleName, actions: [] };
                            moduleById.set(parsed.moduleId, module);
                            data.modules.push(module);
                        } else if (module.name !== parsed.moduleName) {
                            fail(parsed.location, `module ID ${parsed.moduleId} was already assigned to "${module.name}", not "${parsed.moduleName}"`);
                        }
                        module.actions.push(parsed.value);
                        log(`Parsed action "${parsed.moduleName}.${parsed.value.name}"`);
                        break;
                    }
                }
            } catch (error) {
                if (!(error instanceof ApiRefParseError)) {
                    throw error;
                }
                errors.push(error.message);
                log(`ERROR ${error.message}`);
            }
        }
    });

    log(`Scanned ${fileCount} source files and found ${blockCount} documentation blocks.`);
    log(`Parsed ${data.types.length} types, ${data.errors.length} errors, ${data.modules.length} modules.`);
    for (const warning of warnings) {
        log(`WARNING ${warning}`);
    }

    if (blockCount === 0) {
        errors.push(`No <API_REF> documentation blocks found under ${rootFolderPath}`);
    }
    if (version === undefined) {
        errors.push(`No @version directive found under ${rootFolderPath}`);
    }
    if (errors.length > 0) {
        console.error(`[api-ref] Found ${errors.length} parsing error(s); output was not written.`);
        for (const error of errors) {
            console.error(`[api-ref] ERROR ${error}`);
        }
        throw new Error("API reference parsing failed");
    }
    return { data: { ...data, version: version! }, blockCount };
}

function main(): void {
    if (process.argv.length !== 4) {
        console.error("Usage: node generate_api_ref.js <root_folder> <output_file>");
        process.exitCode = 1;
        return;
    }

    const rootFolderPath = path.resolve(process.argv[2]);
    const outputFilePath = path.resolve(process.argv[3]);
    try {
        log(`Starting scan of ${rootFolderPath}`);
        const result = parseApiRefDocs(rootFolderPath);
        api_ref.saveApiRefFile(outputFilePath, result.data);
        log(`Wrote API reference to ${outputFilePath}`);
    } catch (error) {
        const message = error instanceof Error ? error.message : String(error);
        console.error(`[api-ref] Fatal: ${message}`);
        process.exitCode = 1;
    }
}

main();