#!/bin/sh
set -eu
cd "$(dirname "$0")"
sdk=$(xcrun --show-sdk-path)
out=AmbientLED.kext/Contents
opts=
if [ "${1:-}" = diagnostico ]; then
    out=Diagnostico/AmbientLED.kext/Contents
    opts=-DLED_DIAGNOSTIC
fi
if [ "${1:-}" = rojo ]; then
    out=Rojo/AmbientLED.kext/Contents
    opts="-DLED_DIAGNOSTIC -DRED_TEST"
fi
if [ "${1:-}" = color ]; then
    out=Color/AmbientLED.kext/Contents
    opts="-DLED_DIAGNOSTIC -DRGB_CONTROL"
fi
mkdir -p "$out/MacOS"
cp Info.plist "$out/"
plutil -lint "$out/Info.plist"
xcrun clang++ -arch x86_64 -mmacosx-version-min=26.5 -std=c++17 -mkernel -DKERNEL $opts -nostdinc -I"$sdk/System/Library/Frameworks/Kernel.framework/Headers" -isystem "$(clang -print-resource-dir)/include" -fno-exceptions -fno-rtti -fno-common -c AmbientLED.cpp -o "$out/../../AmbientLED.o"
xcrun clang++ -arch x86_64 -mmacosx-version-min=26.5 -nostdlib -Xlinker -kext "$out/../../AmbientLED.o" -lkmodc++ -lkmod -o "$out/MacOS/AmbientLED"
file "$out/MacOS/AmbientLED"
