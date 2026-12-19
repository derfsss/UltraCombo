#!/bin/sh
# gmp and mpfr against newlib, only for binutils configure check (as and ld do not use them)
set -e
R=/build/adtools/native-build/root-newlib; rm -rf $R /build/gmpn /build/mpfrn; mkdir -p /build/gmpn /build/mpfrn
D=/build/srcn   # fresh sources: the ones in downloads/ were configured in place for clib4
export PATH=/build/adtools/native-build/root-cross/bin:$PATH
cd /build/gmpn && CC="ppc-amigaos-gcc -mcrt=newlib" $D/gmp-5.1.3/configure --host=ppc-amigaos --prefix=$R --disable-shared CFLAGS="-O2 -std=gnu89" >/dev/null && make -j12 >/dev/null 2>&1 && make install >/dev/null
cd /build/mpfrn && CC="ppc-amigaos-gcc -mcrt=newlib" $D/mpfr-3.1.6/configure --host=ppc-amigaos --prefix=$R --with-gmp=$R --disable-shared CFLAGS="-O2 -std=gnu89" >/dev/null && make -j12 >/dev/null 2>&1 && make install >/dev/null
ls $R/lib $R/include
