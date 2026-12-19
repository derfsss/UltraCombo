#!/bin/sh
# Native gcc 15 for AmigaOS from AmigaLabs/adtools, with two local fixes for
# native binutils: gmp/mpfr built against clib4, C17 for its old readline, and the warnings gcc 14+ makes errors
# relaxed as the recipe does for clib2.
cd /build/adtools
P=/build/adtools/native-build/root-clib4
rm -rf native-build/binutils-native-build-2.40
t0=$(date +%s)
make -C native-build CROSS_IS_PRESENT=1 SDK_LOC=/sdk -j12 \
  NATIVE_CONFIGURE_ARGUMENTS="--target=ppc-amigaos --host=ppc-amigaos --disable-plugins --disable-gdb --disable-gdbserver --disable-sim --disable-nls --prefix=/gcc --with-gmp=$P --with-mpfr=$P" \
  NATIVE_CFLAGS='CFLAGS="-mcrt=clib4 -Wno-sign-compare -std=gnu17 -O2 -Wno-error=implicit-function-declaration -Wno-error=incompatible-pointer-types -Wno-error=int-conversion"' \
  gcc-native-done-15.3.0 > /build/native4.log 2>&1
rc=$?
echo "exit $rc after $(( $(date +%s) - t0 )) s" >> /build/native4.log
grep -nE " error:|Error [0-9]" /build/native4.log | head -15
tail -5 /build/native4.log
