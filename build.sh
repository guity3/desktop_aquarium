#!/bin/sh
set -e
x86_64-w64-mingw32-windres app.rc -O coff -o app.res
x86_64-w64-mingw32-g++ -std=c++17 -O2 -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 -Wall -Wno-misleading-indentation -Wno-parentheses -municode -mwindows -static -s $X -o ${OUT:-DesktopAquarium.exe} main.cpp app.res -ld2d1 -ld3d11 -ldxgi -ldcomp -ldwrite -ldwmapi -lwtsapi32 -lole32 -luuid -lgdi32
ls -la ${OUT:-DesktopAquarium.exe}
