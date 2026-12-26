#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
asi=build/FrontierReactions.asi
objdump -p "$asi" >build/imports.txt
grep -q 'pei-x86-64' build/imports.txt
grep -q 'DLL Name: ScriptHookRDR2.dll' build/imports.txt
tail -n +3 src/hook.def | sort >build/expected.txt
awk '$NF ~ /^\?/ {print $NF}' build/imports.txt | sort >build/actual.txt
diff -u build/expected.txt build/actual.txt
archive=build/FrontierReactions-Orange-0.3.zip
zip -q -j "$archive" "$asi" FrontierReactions.ini README.md
zip -q "$archive" docs/recherche.md
unzip -t "$archive"
sha256sum "$archive"
