#! /bin/sh --
# by pts@fazekas.hu at Mon Mar 16 20:51:50 CET 2026
test "$ZSH_VERSION" && set -y 2>/dev/null  # SH_WORD_SPLIT for zsh(1). It's an invalid option in bash(1), and it's harmful (prevents echo) in ash(1).
set -ex
test "$0" = "${0%/*}" || cd "${0%/*}"

helper=./helper
#bcc32exe=tools/bcc3250.exe  # Borland C++ 5.0 for Win32 Copyright (c) 1993, 1996 Borland International -- not available for download
bcc32exe=tools/bcc3252.exe  # Borland C++ 5.2 for Win32 Copyright (c) 1993, 1997 Borland International
tasm30exe=tools/tasm30.exe  # Turbo Assembler  Version 3.0  Copyright (c) 1988, 1991 Borland International
#tlink4exe=tools/tlink40.exe  # Turbo Link  Version 4.0 Copyright (c) 1991 Borland International -- still runs on DOS 8086 (kvikdos and emu2, no need for DOSBox), bundled with Borland C++ 2.0
tlink4exe=tools/tlink401.exe  # Turbo Link  Version 4.01 Copyright (c) 1991 Borland International -- still runs on DOS 8086 (kvikdos and emu2, no need for DOSBox)
kvikdos=tools/kvikdos-v1
emu2=tools/emu2-lc-2021.01.upx
perl=tools/miniperl-5.004.04

wine=
! wine cmd /c exit >/dev/null 2>&1 || wine=wine

if ! test -f "$bcc32exe"; then  # Borland C++ 5.02 (== 5.2) C compiler.
  rm -f bcc3252.exe.tmp
  wget -nv -O bcc3252.exe.tmp https://archive.org/download/borland-c5/BorlandC.ISO/BC5%2FBIN%2FBCC32.EXE
  mv bcc3252.exe.tmp "$bcc32exe"
fi
if ! test -f "$tasm30exe"; then  # Turbo Assembler 3.0.
  rm -f tasm.zip.tmp TASM.EXE
  wget -nv -O tasm.zip.tmp https://web.archive.org/web/20140720075445id/https://vaibhavweb.tripod.com/others/tasm.zip
  unzip -o tasm.zip.tmp TASM.EXE
  mv TASM.EXE "$tasm30exe"
  rm -f tasm.zip.tmp
fi
if ! test -f "$tlink4exe"; then  # Turbo Link 4.01.
  rm -f tlink4.zip.tmp TLINK.EXE
  wget -nv -O tlink4.zip.tmp https://web.archive.org/web/20260323143052id/http://www.synchro.net/files/Simtel.Feb-1995/BORLAND/TLINK4.ZIP
  unzip -o tlink4.zip.tmp TLINK.EXE  # Busybox unzip can't decompress it (but Info-Zip unzip can), because the method is not Deflate, but Implode.
  mv TLINK.EXE "$tlink4exe"
  rm -f tlink4.zip.tmp
fi

EXT_OBJ='ext32.obj ext32cpp.obj ext32lib.obj ext32mem.obj'
PART_OBJ='ipl.obj boot_f1x.obj bmboot.obj part.obj part_aux.obj part_bmg.obj part_cmd.obj part_dsk.obj part_fat.obj part_gui.obj part_msg.obj part_tab.obj part_vtc.obj part_wiz.obj'  # part_zip.obj
ADDON_OBJ='gui.obj cmos.obj common.obj'

# Not reliable, still can't run taasm31.exe on Ubuntu 14.04: if "$kvikdos" --kvm-check >/dev/null 2>&1; then kvikdosemu="$kvikdos"
if "$kvikdos" "$tasm30exe" >/dev/null 2>&1; then kvikdosemu="$kvikdos"  # kvikdos is faster than emu2, but kvikdos needs a working KVM on Linux i386 or amd64.
else kvikdosemu="$emu2"
fi

gcc -s -O2 -Wno-unused-result -o helper helper.c
"$helper" -exp_msg en part_msg.c part_msg.h  # We use part_msh.c and part_msh.h instead.

for f in bmboot.asm boot_f1x.asm ext32.asm ext32cpp.asm ext32lib.asm ext32mem.asm ipl.asm; do
  "$kvikdosemu" "$tasm30exe" /t /q /ml /m3 /l "$f"
done

for f in part_msg.c part.cpp part_aux.cpp part_bmg.cpp part_cmd.cpp part_dsk.cpp part_fat.cpp part_gui.cpp part_tab.cpp part_vtc.cpp part_wiz.cpp gui.cpp cmos.cpp common.cpp; do
  if test "$wine"; then
    # -q: quiet: display fewer messages on stderr (not supported by BCC 5.2)
    # -d: merge duplicate strings
    # -O: Optinuze jumps.
    # -02 : Generate fastest possible code.
    # -S: create .asm (rather than .obj) output
    # -u-: don't prepend underscore to global variable names
    # -x-: disable C++ exceptions
    "$wine" "$bcc32exe" -I. -d -O -O2 -S -u- -x- -o"${f%.*}.asx" "$f"  # !! get rid of `test -f'.
  else
    test -f "${f%.*}.asx"  # Must be precompiled elsewhere.
  fi
  "$perl" -pi -e 's@^[ \t]*model[ \t]+flat\r?\n@model small\r\n@' "${f%.*}.asx"  # "$helper" -fix_asm "${f%.*}.asx"
  # TASM flag /mv255 can't make public symbols longer than 63 bytes, e.g. it truncates @CMOS@RTCTime@$bctr$q19CMOS@RTCTime@Format22CMOS@RTCTime@HourRangeccccccccc to @CMOS@RTCTime@$bctr$q19CMOS@RTCTime@Format22CMOS@RTCTime@HourRa . WASM doesn't truncate.
  "$kvikdosemu" "$tasm30exe" /t /q /ml /m3 /l "${f%.*}.asx"  # No size change, but some code or data parts have been reordered. 
done

echo "${EXT_OBJ} ${PART_OBJ} ${ADDON_OBJ}" >part.lnk

"$kvikdosemu" "$tlink4exe" /m /s /C /l /3 /c /n @part.lnk part.exe  # TLINK 4.0. No -M flag. Only /m (not -m etc.) works with emu2. kvikdos supports both / and -.
"$helper" -fix_exe part.exe
"$perl" -pi -0777 -e 'vec($_, 0x1f, 8) = 0x71' part.exe  # Fix TLINK version indicator byte for bytewise identical comparison below.
# This achieves the full reproduction of part.exe in Radish Partition Manager 2.44.
cmp part.exe.orig part.exe

: "$0" OK.
