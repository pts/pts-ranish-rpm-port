#! /bin/sh --
# by pts@fazekas.hu at Mon Mar 16 20:51:50 CET 2026
test "$ZSH_VERSION" && set -y 2>/dev/null  # SH_WORD_SPLIT for zsh(1). It's an invalid option in bash(1), and it's harmful (prevents echo) in ash(1).
set -ex
test "$0" = "${0%/*}" || cd "${0%/*}"

# !! Use earlier wasm and wlink.
# !! Remove unused ftol from ext32cpp.asm
# !! Also do all '!!' in *.c, *.cpp, *.asm.

bcc32=tools/bcc32-5.5.1  # Borland C++ 5.5.1 for Win32 Copyright (c) 1993, 2000 Borland
wasm=tools/wasm-ow2023-03-04  # Open Watcom Assembler Version 2.0 beta Mar  4 2023 00:50:30 (32-bit)  # !! Use.
wlink=tools/wlink-ow2023-03-04.upx  # Open Watcom Linker Version 2.0 beta Mar  4 2023 00:51:12 (32-bit)  # !! Use.
tasm30exe=tools/tasm30.exe  # Turbo Assembler  Version 3.0  Copyright (c) 1988, 1991 Borland International
kvikdos=tools/kvikdos-v1
emu2=tools/emu2-lc-2021.01.upx
perl=tools/miniperl-5.004.04

if ! test -f "$tasm30exe"; then  # Turbo Assembler 3.0.
  rm -f tasm.zip.tmp TASM.EXE
  wget -nv -O tasm.zip.tmp https://web.archive.org/web/20140720075445id/https://vaibhavweb.tripod.com/others/tasm.zip
  unzip -o tasm.zip.tmp TASM.EXE
  mv TASM.EXE "$tasm30exe"
  rm -f tasm.zip.tmp
fi

EXT_OBJ='ext32.obj ext32cpp.obj ext32lib.obj ext32mem.obj'
PART_OBJ='ipl.obj boot_f1x.obj bmboot.obj part.obj part_aux.obj part_bmg.obj part_cmd.obj part_dsk.obj part_fat.obj part_gui.obj part_msh.obj part_tab.obj part_vtc.obj part_wiz.obj'  # part_zip.obj


# Not reliable, still can't run taasm31.exe on Ubuntu 14.04: if "$kvikdos" --kvm-check >/dev/null 2>&1; then kvikdosemu="$kvikdos"
if "$kvikdos" "$tasm30exe" >/dev/null 2>&1; then kvikdosemu="$kvikdos"  # kvikdos is faster than emu2, but kvikdos needs a working KVM on Linux i386 or amd64.
else kvikdosemu="$emu2"
fi

for f in bmboot.asm boot_f1x.asm ext32.asm ext32cpp.asm ext32lib.asm ext32mem.asm ipl.asm; do
  "$kvikdosemu" "$tasm30exe" /t /q /ml /m3 "$f"
  mv "${f%.*}.obj" "${f%.*}.o"
done

for f in part_msh.c part.cpp part_aux.cpp part_bmg.cpp part_cmd.cpp part_dsk.cpp part_fat.cpp part_gui.cpp part_tab.cpp part_vtc.cpp part_wiz.cpp; do
  # -q: quiet: display fewer messages on stderr, e.g. omit the logo (but, unfortunately still prints the source filename)
  # -d: merge duplicate strings (it makes a difference)
  # -O1: enable optimization for code size (implies: -O, -Ob, -Oe, -Og, -Oi, -Ol, -Om, -Op, -Ot, -Ov, -k-, -Oc, -Z)
  # -Z: enable register variable optimization (implied by -O1)
  # -k-: don't add standard stack frame (`mov ebp, esp') if not needed (implied by -O1)
  # -S: create .asm (rather than .obj) output
  # -u-: don't prepend underscore to global variable names
  # -x-: disable C++ exceptions
  # -RT-: disable C++ run-time type information (RTTI)
  # -N-: don't check stack overflow (enabled by default)
  # -v-: disable source-level debugging (enabled by default)
  # -f-: no floating point (it doesn't make a difference)
  # The original command-line flags for BCC 5.02 (5.2) bcc32.exe were: -O -O2
  "$bcc32" -q -d -O1 -S -u- -x- -RT- -o"${f%.*}.asx" "$f"
  "$perl" -we 'use integer; use strict; my $seg = ""; my $has = 0;
      # Without `.model small`, WLINK would resolve some object addresses incorrectly. The references to `extrn` symbols in part_aux.o would be OK though. Maybe some extrn references based on _DATA16X (while referring to _DATA) would be incorrect.
      my %jxxs = (jo=>0x70, jno=>0x71, jb=>0x72, jc=>0x72, jnae=>0x72, jae=>0x73, jnb=>0x73, jnc=>0x73, je=>0x74, jz=>0x74, jne=>0x75, jnz=>0x75, jbe=>0x76, jna=>0x76, ja=>0x77, jnbe=>0x77, js=>0x78, jns=>0x79, jp=>0x7a, jpe=>0x7a, jnp=>0x7b, jpo=>0x7b, jl=>0x7c, jnge=>0x7c, jge=>0x7d, jnl=>0x7d, jle=>0x7e, jng=>0x7e, jg=>0x7f, jnle=>0x7f, jcxz=>0x3e, jmp=>0xeb);
      while (<STDIN>) {
        if (s@^[ \t]*model[ \t]+flat\r?\n@.model small\r\n@) {}
        elsif (m@^(\S+)[ \t]+segment[ \t]+virtual\r?$@) { $seg = $1; $_ = "" }
        elsif (m@^(\S+)[ \t]ends\r?$@ and $1 eq $seg) { $_ = $has ? "\@$seg equ $seg\r\npublic $seg\r\n" : ""; $seg = ""; $has = 0 }
        elsif (m@^\x40(\S+)[ \t]+(proc|endp|label)\b@ and $1 eq $seg) { s@^\x40@@; $has = 1 }
        elsif (s@^\t(j[a-z]+)[ \t]+short[ \t]+(\x40\S+)\r\n@ sprintf("\tdb 0%Xh, %s-(\$+2)  ; %s short %s\r\n", $jxxs{$1}, $2, $1, $2) @e) {}  # To avoid WASM error `E043: Jump out of range`. WASM cannot optimize jumps that smartly, especially in some complicated cases where the delta is 0x7f.
        elsif (s@^\tsbb[ \t]+ecx,[ \t]*ecx\r\n@\tdw 0C91Bh  ; sbb ecx, ecx\r\n@) {}  # Force TASM instruction encoding.  !! Remove later.
        elsif (s@^\tcmp[ \t]+ax,[ \t]*(-?\d+)\r\n@dw 3D66h, $1  ; cmp ax, $1\r\n@) {}  # Force TASM instruction encoding.  !! Remove later.
        print
      }' <"${f%.*}.asx" >"${f%.*}.asy"
  "$wasm" -q -c -nm="$f" "${f%.*}.asy"  # Creates "${f%.*}.o".
done

# Warning disabled: W1080: file part.obj is a 32-bit object file
# Warning disabled: W1172: stack size is less than 512 bytes
# Error disabled: E2064: cannot combine 32-bit segments (_DATA) with 16-bit segments (_DATA16X)
# It crashes (Segmentation fault) for *.asz; it works for *.asw.
# It's important to have ext32.obj first, because it defines the segment order.
# Specifying `wlink option fullheader' changes the .exe header size from 0x20 to 0x40 bytes. It's still too small, we want 0x200 for compatibility with TLINK.
"$wlink" op q form dos disable 1080 disable 1172 disable 2064 op st=0 \
    n part.exe f ext32.o f ext32cpp.o f ext32lib.o f ext32mem.o f ipl.o f boot_f1x.o f bmboot.o f part.o f part_aux.o f part_bmg.o f part_cmd.o f part_dsk.o f part_fat.o f part_gui.o f part_msh.o f part_tab.o f part_vtc.o f part_wiz.o
"$perl" -w -0777 -pi -e 'use integer; use strict;  # Set $hdrsize2 to 0x20, for compatibility with WLINK output.
    {  # !! Do not do this, keep and check $hdrsize == 2. This changes the output part.exe. Will it still work?
      my($mz_signature, $lastsize, $nblocks, $nreloc, $hdrsize) = unpack("a2v4", $_);
      die("fatal: bad DOS .exe MZ signature\n") if $mz_signature ne "MZ";
      my $hdrsize2 = 0x20;
      die("fatal: expected DOS .exe without relocations\n") if $nreloc;
      die("fatal: DOS .exe header too short\n") if $hdrsize < 2;
      die("fatal: DOS .exe header too long\n") if $hdrsize > $hdrsize2;
      my $diff = ($hdrsize2 - $hdrsize) << 4;
      substr($_, $hdrsize << 4, 0) = "\0" x $diff;
      my $imgsize = (($lastsize & 0x1ff) or 0x200) + (($nblocks - 1) << 9);
      my $lastsize2 = ($imgsize + $diff) & 0x1ff;
      my $nblocks2 = ($imgsize + $diff + 0x1ff) >> 9;
      substr($_, 2, 4 << 1) = pack("v4", $lastsize2, $nblocks2, $nreloc, $hdrsize2);  # -fix_exe will set minalloc and macalloc.
   }
   {
      my($lastsize, $nblocks, $nreloc, $hdrsize, $ip, $cs) = unpack("x2v4x10v2", $_);
      die("fatal: DOS .exe header too short\n") if $hdrsize < 2;
      my $imgsize = (($lastsize & 0x1ff) or 0x200) + (($nblocks - 1) << 9);
      die("fatal: bad DOS .exe image size\n") if $imgsize != length($_);
      my $ss = (($imgsize + 0xf) >> 4) - $hdrsize;
      my $sp = 0x400;
      my $checksum = 0;
      my $minalloc = ($sp + 0xf) >> 4;  # This overallocates by a bit, but it is safe.
      my $maxalloc = 0xffff;
      my $relocpos = 0x3e;  # TLINK and 4.01 7.1.30.1 emit 0x3e. It is unused, because n_reloc_entries == 0.
      my $noverlay = 0;
      my $filler28 = 1;  # TLINK 4.0--7.1.30.1 emits the same.
      my $filler30 = 0x71fb;  # TLINK 4.01 emits 0x30fb. TLINK 7.1.30.1 emits 0x71fb.
      my $filler32 = 0x726a;  # TLINK 4.0--7.1.30.1 emits the same.
      substr($_, 2, 0x20) = pack("v16", $lastsize, $nblocks, $nreloc, $hdrsize, $minalloc, $maxalloc, $ss, $sp, $checksum, $ip, $cs, $relocpos, $noverlay, $filler28, $filler30, $filler32);
    }' part.exe
chmod -x part.exe
cmp part.exe.good part.exe

: "$0" OK.
