#!/usr/bin/env bash
set -euo pipefail

# Usage:
#   ./downloadDeps.sh [VERSION] [YEAR]
# Defaults:
#   VERSION=3460000 (SQLite 3.46.0)
#   YEAR=2024
# You can also override via env vars: DEPS_DIR (default: deps), TARGET_DIR (default: sqlite)

VERSION="${1:-3460000}"
YEAR="${2:-2024}"
DEPS_DIR="${DEPS_DIR:-deps}"
TARGET_DIR="${TARGET_DIR:-sqlite}"

ZIP_NAME="sqlite-amalgamation-${VERSION}.zip"
DOWNLOAD_URL="https://www.sqlite.org/${YEAR}/${ZIP_NAME}"
ZIP_PATH="${DEPS_DIR}/${ZIP_NAME}"
EXTRACT_DIR="${DEPS_DIR}/sqlite-amalgamation-${VERSION}"

# Ensure directories exist
mkdir -p "${DEPS_DIR}" "${TARGET_DIR}"

echo "Downloading SQLite amalgamation ${VERSION} from ${DOWNLOAD_URL}" >&2
if [[ ! -f "${ZIP_PATH}" ]]; then
  if command -v curl >/dev/null 2>&1; then
    curl -fL "${DOWNLOAD_URL}" -o "${ZIP_PATH}"
  elif command -v wget >/dev/null 2>&1; then
    wget -O "${ZIP_PATH}" "${DOWNLOAD_URL}"
  else
    echo "Error: Neither curl nor wget is available." >&2
    exit 1
  fi
else
  echo "Zip already exists at ${ZIP_PATH}, skipping download." >&2
fi

echo "Extracting ${ZIP_NAME} to ${EXTRACT_DIR}" >&2
rm -rf "${EXTRACT_DIR}" || true
if command -v unzip >/dev/null 2>&1; then
  unzip -q -o "${ZIP_PATH}" -d "${DEPS_DIR}"
elif command -v bsdtar >/dev/null 2>&1; then
  bsdtar -xf "${ZIP_PATH}" -C "${DEPS_DIR}"
else
  echo "Error: Neither unzip nor bsdtar is available to extract zip files." >&2
  exit 1
fi

SQLITE3_C="${EXTRACT_DIR}/sqlite3.c"
SQLITE3_H="${EXTRACT_DIR}/sqlite3.h"

if [[ ! -f "${SQLITE3_C}" ]]; then
  echo "Error: Could not find sqlite3.c at ${SQLITE3_C}" >&2
  exit 1
fi
if [[ ! -f "${SQLITE3_H}" ]]; then
  echo "Error: Could not find sqlite3.h at ${SQLITE3_H}" >&2
  exit 1
fi

echo "Copying sqlite3.c and sqlite3.h into ${TARGET_DIR}" >&2
cp -f "${SQLITE3_C}" "${TARGET_DIR}/sqlite3.c"
cp -f "${SQLITE3_H}" "${TARGET_DIR}/sqlite3.h"

echo "Done. Files copied to ${TARGET_DIR}" >&2


