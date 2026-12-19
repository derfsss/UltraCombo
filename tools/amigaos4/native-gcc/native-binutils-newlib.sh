#!/bin/sh
# Native binutils 2.40 against newlib: the clib4 build fails writing objects
# (clib4 ignores an fseek past the end of a file, and BFD writes sections there).
# newlib has neither PATH_MAX nor _PC_PATH_MAX, which libiberty needs to use realpath
export ac_cv_func_realpath=no
t0=$(date +%s)
PATH="/build/adtools/native-build/root-cross/bin:$PATH" make -C /build/adtools/binutils-build native -j12 \
  BINUTILS_VERSION=2.40 SRC_DIR=../binutils/repo PREFIX=/gcc \
  NATIVE_BUILD_DIR=/build/adtools/native-build/binutils-native-newlib-2.40 \
  NATIVE_CONFIGURE_ARGUMENTS="--target=ppc-amigaos --host=ppc-amigaos --disable-plugins --disable-gdb --disable-gdbserver --disable-sim --disable-nls --prefix=/gcc --with-gmp=/build/adtools/native-build/root-newlib --with-mpfr=/build/adtools/native-build/root-newlib" \
  NATIVE_LDFLAGS="LDFLAGS=-mcrt=newlib" \
  NATIVE_CFLAGS="CFLAGS=\"-mcrt=newlib -Wno-sign-compare -std=gnu17 -O2 -Wno-error=implicit-function-declaration -Wno-error=incompatible-pointer-types -Wno-error=int-conversion\"" \
  > /build/native-bu-newlib.log 2>&1
echo "exit $? after $(( $(date +%s) - t0 )) s" >> /build/native-bu-newlib.log
# The full build stops in readelf (off64_t) and a testsuite tool (memory.h):
# only as and ld are bundled, so build those two directly.
B=/build/adtools/native-build/binutils-native-newlib-2.40
PATH="/build/adtools/native-build/root-cross/bin:$PATH" make -C $B -j12 all-gas >> /build/native-bu-newlib.log 2>&1
PATH="/build/adtools/native-build/root-cross/bin:$PATH" make -C $B/ld -j12 >> /build/native-bu-newlib.log 2>&1
