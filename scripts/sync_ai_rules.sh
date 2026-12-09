#!/usr/bin/env bash
# Copies AI_RULES.md to every place a coding assistant will look for it.
set -euo pipefail
cd "$(dirname "$0")/.."
for dest in CLAUDE.md AGENTS.md .github/copilot-instructions.md .continue/rules/cpp-course.md .clinerules; do
    mkdir -p "$(dirname "$dest")"
    cp AI_RULES.md "$dest"
    echo "updated $dest"
done
