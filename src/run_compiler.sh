#!/bin/sh
set -e
ROOT="$1"; GRAMMAR="$2"; EXE="$3"; INPUT="$4"

TMP_DIR="$(mktemp -d "${TMPDIR:-/tmp}/spl.XXXXXX")"
trap 'rm -rf "$TMP_DIR"' EXIT

"$ROOT/build/bin/lexer"   -g "$GRAMMAR" -t "$TMP_DIR/tokens.json" "$INPUT"
"$ROOT/build/bin/parser"  -g "$GRAMMAR" -a "$TMP_DIR/ast.json"    "$TMP_DIR/tokens.json"
"$ROOT/build/bin/codegen" -g "$GRAMMAR" -o "$TMP_DIR/out.ll"      "$TMP_DIR/ast.json"

clang -Wno-override-module "$TMP_DIR/out.ll" "$ROOT"/libruntime/*.c -o "$EXE"