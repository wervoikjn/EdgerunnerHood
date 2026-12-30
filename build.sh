#!/bin/bash
# Builds out/EdgerunnerHood.asi. Needs clang, lld and llvm (tested with clang 23.1.7 on Linux). No other libraries are used.
set -e
mkdir -p out
llvm-dlltool -m i386:x86-64 -d k.def -l k.lib
llvm-dlltool -m i386:x86-64 -d u.def -l u.lib
clang -target x86_64-pc-windows-msvc -O2 -mavx -ffreestanding -fno-builtin -fms-extensions -mno-stack-arg-probe -Wall -Wno-missing-declarations -Wno-unused-function -c hood4.c -o hood4.obj
lld-link /dll /entry:DllMain /nodefaultlib /out:out/EdgerunnerHood.asi hood4.obj k.lib u.lib
sha256sum out/EdgerunnerHood.asi
