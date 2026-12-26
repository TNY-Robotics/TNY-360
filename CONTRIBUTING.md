# 🤝 Contributing to TNY-360

Thanks for wanting to contribute! TNY-360 is a fully open-source quadruped robot, and contributions of every kind are welcome: firmware, CAD, PCBs, documentation, or bug reports.

> **📚 Just want to fix the documentation (website)?**
> The official docs live in a separate repo: **[TNY-Robotics/Website](https://github.com/TNY-Robotics/Website)**. For wording, typos or page structure, open your issue/PR **there**, not here.

This page explains **how** to contribute. Once you open an issue or a pull request, GitHub will pre-fill structured templates that guide you through the details (context, files, changes, testing...).

---

## 🐛 Reporting problems (Issues)

When you open an issue, GitHub will ask you to pick a template:

| Template | Use it for |
|---|---|
| 🐞 **Bug Report** | Something broken in the firmware, hardware, assembly or docs |
| 🔧 **Build / Hardware Question** | Trouble sourcing, assembling, servo modding or wiring |
| ✨ **Feature Request** | A new feature or improvement idea |

Before opening an issue:

1. Check the [official documentation](https://tny-robotics.com/docs/tny-360/) — many build questions are already answered there.
2. Search [existing issues](https://github.com/TNY-Robotics/TNY-360/issues) to avoid duplicates.
3. For quick questions, the [Discord](https://discord.gg/XGABkx5A4y) is often faster.

Please fill every section of the template — the **context**, **steps to reproduce**, and **hardware details** (servo modding, PCB revisions, battery) are what allow us to reproduce and fix your problem.

---

## 📚 Documentation changes (cross-repo)

The official documentation lives in the [TNY-Robotics/Website](https://github.com/TNY-Robotics/Website) repo. It **automatically** pulls the BOM tables, gerber views and 3D models from the `main` branch of this repo — so updated PCB/CAD exports update the docs on their own.

But the *written* guide (build steps, assembly instructions, API reference...) lives in the Website repo. So:

- If your change here affects something the docs describe (new build step, changed assembly, new PCB version, firmware behavior/API change...), **open a matching PR in TNY-Robotics/Website** with the doc update.
- **Cross-reference both PRs** in their descriptions (e.g. `Docs PR: TNY-Robotics/Website#12` in each side) so reviewers can follow both halves of the change. The PR template below has a "Documentation impact" section for exactly this.

⚠️ The docs load files by fixed paths (`CAD/5.Exported/STLs/...`, `PCBs/<board>/<version>/...`). **Renaming or moving exported files breaks the doc pages** — coordinate with a Website PR whenever you rename.

---

## 🔀 Contributing code or hardware (Pull Requests)

Every pull request is pre-filled with a template covering:

- **Summary & Context** — what the PR does and why
- **Areas touched** — firmware, CAD, PCBs or docs, with the main files listed
- **Changes** — detailed description of what you modified
- **Testing** — how you verified it (build, real robot test, regressions)

### General rules

- **One topic per PR.** Keep changes focused; don't mix unrelated fixes.
- **Firmware:** follow the ESP-IDF coding style (the project uses clang-format — run `idf.py clang-format` or format your C/C++ accordingly).
- **CAD:** submit the FreeCAD source files along with the exported STL/3MF when possible.
- **PCBs:** describe what changed electrically and why.
- **Documentation:** if your change alters the build process or behavior, update the relevant docs too.
- **Test before submitting.** A PR that hasn't been flashed/tested on a real robot will need tests before it can be merged — say so honestly in the template.

### Workflow

1. **Fork** the repository (or join the team if you're a regular contributor).
2. **Create a branch** from `dev` with a descriptive name (e.g. `fix/calibration-loop`, `cad/head-v2`).
3. **Make your changes** with clear, small commits.
4. **Open a Pull Request** against `dev` and fill the template completely.
5. A maintainer reviews it — expect a few rounds of feedback; that's normal and helpful, not a rejection. 😊

---

## 📄 Licensing

By contributing, you agree that your contributions are licensed under the same license as the project: **CC BY-NC-SA 4.0** (free to share and adapt for non-commercial use, with attribution and share-alike).

---

## 💬 Questions?

- Email: contact@tny-robotics.com
- Discord: https://discord.gg/XGABkx5A4y

Thanks for helping build the next generation of affordable robots! 🐶🤖