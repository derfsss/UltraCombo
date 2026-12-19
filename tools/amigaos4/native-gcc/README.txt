Native gcc 15.3.0 + binutils 2.40 for AmigaOS 4, bundled as UltraCombo's tools/gcc
================================================================================

Sources: sources.txt (AmigaLabs/adtools 4551c9fb, its gcc 15 branch and binutils commits).
Built in docker container uc-adtools (volume uc-adtools:/build), image clib4-dev:os4-gcc15,
SDK_54.25.lha mounted at /sdk.

1. native-build.sh: gmp/mpfr against clib4 (root-clib4), then native binutils and gcc
   with -mcrt=clib4, gnu17 and relaxed gcc 14+ errors.
2. binutils-amigaos-seek.patch (bfd/bfdio.c): AmigaOS file systems refuse a seek past
   the end of a file, and BFD writes sections before their headers, so as and ld
   failed writing every object. The patch fills the gap with zeros. After applying it,
   rebuild only gas and ld in native-build/binutils-native-build-2.40:
     make -C $B all-gas; make -C $B/ld
3. Bundle (stripped: --strip-all --strip-unneeded-rel-relocs -R.comment), 45 MB,
   19 MB as .lha:
     bin/gcc, libexec/gcc/ppc-amigaos/15.3.0/cc1, ppc-amigaos/bin/{as,ld},
     lib/gcc/ppc-amigaos/15.3.0/libgcc.a. No headers: modules need none.

Not used (kept for the record): native-binutils-newlib.sh and gmp-newlib.sh build
as/ld against newlib. Without the seek patch newlib fails the same way ("Illegal
seek"). Both builds then said "cannot find -lgcc", which the explicit libgcc.a path
fixes, so newlib might work too. clib4 was kept so that one C library is used throughout.
native-build.sh does not apply the seek patch itself, and the stale clib4 libgmp/libmpfr
in the image's SDK/local/clib4/lib had to be moved aside by hand (to
/build/stale-clib4-libs) before it would build.
/build/gcc-bundle.lha predates the patched as/ld and includes the headers: rebuild it.

Program-side requirements (src/rec_build.c): -nostdinc (the default include folders
are on volumes a player may not have, and cc1 treats a missing volume as an error),
and libgcc.a passed by its AmigaOS path rather than -lgcc.

Results on the X5000: first-run build 12 min 16 s; module state hash 2bd29d5b5538c3a9
at frame 4400, the same as the linked-in and cross-compiled builds.
