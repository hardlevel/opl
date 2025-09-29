#!/bin/bash
cd ~/gsKit-src
export PS2DEV=/usr/local/ps2dev
export PS2SDK=/usr/local/ps2dev/ps2sdk
export GSKIT=/usr/local/ps2dev/gsKit
export PATH=/usr/local/ps2dev/ps2sdk/bin:/usr/local/ps2dev/bin:/usr/local/ps2dev/ee/bin:/usr/local/ps2dev/iop/bin:/usr/local/ps2dev/dvp/bin:$PATH

# Remove existing LTO libraries completely
rm -rf /usr/local/ps2dev/gsKit/lib_temp
mkdir -p /usr/local/ps2dev/gsKit/lib_temp
mv /usr/local/ps2dev/gsKit/lib/* /usr/local/ps2dev/gsKit/lib_temp/ 2>/dev/null || true

# Build without make to avoid the makefile's cmake command
rm -rf build
cmake -S . -B build -Wno-dev "-DCMAKE_TOOLCHAIN_FILE=$PS2SDK/ps2dev.cmake" "-DCMAKE_INSTALL_PREFIX=$PS2DEV/gsKit" -DBUILD_SHARED_LIBS=OFF -DCMAKE_BUILD_TYPE=RelWithDebInfo "-DCMAKE_PREFIX_PATH=$PS2SDK/ports" "-DCMAKE_EXE_LINKER_FLAGS_INIT=-L$PS2SDK/ee/lib -L$PS2SDK/ports/lib -Wl,-zmax-page-size=128 -T$PS2SDK/ee/startup/linkfile" "-DCMAKE_C_FLAGS=-fno-lto -I$PS2SDK/common/include" "-DCMAKE_CXX_FLAGS=-fno-lto -I$PS2SDK/common/include" "-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF"
cmake --build build
cmake --install build

# Clean up and restore only non-LTO libraries
rm -f /usr/local/ps2dev/gsKit/lib/*
cp /usr/local/ps2dev/gsKit/lib_temp/libgskit_toolkit.a /usr/local/ps2dev/gsKit/lib/ 2>/dev/null || true
cp /usr/local/ps2dev/gsKit/lib_temp/pkgconfig/* /usr/local/ps2dev/gsKit/lib/pkgconfig/ 2>/dev/null || true
rm -rf /usr/local/ps2dev/gsKit/lib_temp