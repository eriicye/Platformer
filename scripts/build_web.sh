#!/usr/bin/env bash
# Builds the WebAssembly version with Emscripten and copies it to docs/ for GitHub Pages.
# Needs the Emscripten SDK on PATH (macOS: `brew install emscripten`).
set -euo pipefail

cd "$(dirname "$0")/.."

emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
cmake --build build-web

mkdir -p docs
cp build-web/Platformer.js build-web/Platformer.wasm build-web/coi-serviceworker.js docs/
cp build-web/Platformer.html docs/index.html   # GitHub Pages serves index.html
touch docs/.nojekyll                           # no Jekyll processing

echo "Done. Commit docs/ and set GitHub Pages to deploy from the /docs folder."
