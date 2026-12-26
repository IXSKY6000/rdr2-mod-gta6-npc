#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
zig=${ZIG:-zig}
"$zig" dlltool -m i386:x86-64 -d src/hook.def -l build/hook.lib
"$zig" cc -target x86_64-windows-gnu -c -std=c++17 -Wall -Wextra -Werror -fno-exceptions -fno-rtti -O2 src/plugin.cpp -o build/plugin.o
"$zig" cc -target x86_64-windows-gnu -shared -O2 -s build/plugin.o build/hook.lib -o build/FrontierReactions.asi
