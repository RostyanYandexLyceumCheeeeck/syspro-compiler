#!/bin/sh
set -e
ROOT="$1"; GRAMMAR="$2"; AST="$3"; LLVM="$4"; INPUT="$5"
TOKENS="$LLVM"_out.json

"$ROOT/build/bin/lexer"   -g "$GRAMMAR" -t "$TOKENS" "$INPUT"
"$ROOT/build/bin/parser"  -g "$GRAMMAR" -a "$AST"    "$TOKENS"
"$ROOT/build/bin/codegen" -g "$GRAMMAR" -o "$LLVM"   "$AST"
