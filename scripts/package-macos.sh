#!/usr/bin/env bash
# Package macOS AU + VST3 from a CMake build tree into release/*.zip
# Run from repo root after: cmake --build build --config Release

set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
VERSION="${THURMAN_VERSION:-1.0.0}"
BUILD_DIR="${THURMAN_BUILD_DIR:-$ROOT/build}"
OUT_DIR="$ROOT/release"
STAGE="$OUT_DIR/_stage_mac"
ZIP_NAME="ThurmanPlate-${VERSION}-macOS.zip"

mkdir -p "$OUT_DIR"
rm -rf "$STAGE"
mkdir -p "$STAGE"

# JUCE CMake artefact layout (version may vary slightly by JUCE):
#   build/ThurmanPlate_artefacts/Release/VST3/Thurman Plate.vst3
#   build/ThurmanPlate_artefacts/Release/AU/Thurman Plate.component
shopt -s nullglob
VST3_CANDIDATES=(
  "$BUILD_DIR"/ThurmanPlate_artefacts/*/VST3/*.vst3
  "$BUILD_DIR"/ThurmanPlate_artefacts/VST3/*.vst3
)
AU_CANDIDATES=(
  "$BUILD_DIR"/ThurmanPlate_artefacts/*/AU/*.component
  "$BUILD_DIR"/ThurmanPlate_artefacts/AU/*.component
)

VST3_PATH="${VST3_CANDIDATES[0]:-}"
AU_PATH="${AU_CANDIDATES[0]:-}"

if [[ -z "$VST3_PATH" || ! -e "$VST3_PATH" ]]; then
  echo "ERROR: VST3 bundle not found under $BUILD_DIR"
  find "$BUILD_DIR" -name "*.vst3" 2>/dev/null || true
  exit 1
fi

if [[ -z "$AU_PATH" || ! -e "$AU_PATH" ]]; then
  echo "ERROR: AU component not found under $BUILD_DIR"
  find "$BUILD_DIR" -name "*.component" 2>/dev/null || true
  exit 1
fi

echo "Packaging:"
echo "  VST3: $VST3_PATH"
echo "  AU:   $AU_PATH"

cp -R "$VST3_PATH" "$STAGE/"
cp -R "$AU_PATH" "$STAGE/"
cp "$ROOT/scripts/INSTALL-mac.txt" "$STAGE/INSTALL.txt"

# Ad-hoc sign so Gatekeeper is less angry for local/friend installs (no Apple ID required).
if command -v codesign >/dev/null 2>&1; then
  codesign --force --deep --sign - "$STAGE"/*.vst3 || true
  codesign --force --deep --sign - "$STAGE"/*.component || true
fi

ZIP_PATH="$OUT_DIR/$ZIP_NAME"
rm -f "$ZIP_PATH"
(
  cd "$STAGE"
  zip -r "$ZIP_PATH" .
)

rm -rf "$STAGE"
echo "Wrote $ZIP_PATH"
ls -lh "$ZIP_PATH"
