import * as fs from 'fs';
import * as path from 'path';

///*** USAGE ***///
/**
 * To document the API version (exactly once in the project), use :
 * <API_REF>
 * @version [major.minor.patch]
 *
 * To document structs, use :
 * /** <API_REF>
 * @type [your struct name]
 * @desc [your struct description]
 * @field [field name] [field type] [field description]
 * ... other fields
 * 
 * To document enums, use :
 * /** <API_REF>
 * @type [your enum name]
 * @desc [your enum description]
 * @value [enum value name] [enum value description]
 * ... other enum values
 * 
 * To document errors, use :
 * /** <API_REF>
 * @error [error id, format 0xAABBCCDD, AA = moduleID, BB = submoduleID, CC = codeID, DD = severity] [error name]
 * @desc [error description (what the error means)]
 * @fix [error fix description (how to fix the error)]
 * @payload [payload field name] [payload field type] [payload field description]
 * ... other payload fields
 * 
 * To document actions (in modules), use :
 * /** <API_REF>
 * @module [module name] [module id]
 * @action [action name] [action id]
 * @desc [action description]
 * @arg [argument name] [argument type] [argument description]
 * ... other argument fields
 * @result [result name] [result type] [result description]
 * ... other result fields
 * @impl [done|nope|todo] (done = implemented, nope = not implemented, todo = planned)
 * */

export type ApiRefType = {
    type: 'struct'|'enum'
    name: string;
    desc: string;
    values?: { name: string; desc: string; }[];
    fields?: { name: string; type: string; desc: string; }[];
}

export type ApiRefError = {
    id: string;
    name: string;
    desc: string;
    fix: string;
    payload: { name: string; type: string; desc: string; }[];
}

export type ApiRefModule = {
    id: string;
    name: string;
    actions: {
        id: string;
        name: string;
        desc: string;
        impl: 'done'|'nope'|'todo';
        args: { name: string; type: string; desc: string; }[];
        results: { name: string; type: string; desc: string; }[];
    }[];
}

export type ApiRefData = {
    version: string;
    types: ApiRefType[];
    errors: ApiRefError[];
    modules: ApiRefModule[];
}

function parseApiRefFile(fileContents: string): ApiRefData {
    const jsonData = JSON.parse(fileContents);
    if (!jsonData || !jsonData.types || !jsonData.errors || !jsonData.modules) {
        throw new Error('Invalid API reference file format');
    }
    return jsonData;
}

function readApiRefFile(filePath: string): string {
    return fs.readFileSync(filePath, 'utf-8');
}

export function loadApiRefFile(filePath: string): ApiRefData {
    const absolutePath = path.resolve(filePath);
    const fileContents = readApiRefFile(absolutePath);
    return parseApiRefFile(fileContents);
}

export function saveApiRefFile(filePath: string, data: ApiRefData): void {
    const absolutePath = path.resolve(filePath);
    const jsonData = JSON.stringify(data, null, 4);
    fs.writeFileSync(absolutePath, jsonData, 'utf-8');
}