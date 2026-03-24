# pts-ranish-rpm-port: source port of Ranish Partition Manager (RPM) 2.44 and 2.46 to modern build hosts

pts-ranish-rpm-port is a source of Ranish Partition Manager (RPM) 2.44 and
2.46 to Linux i386 and Linux amd64 host (and Docker), so that it can be
built on Linux with only free-to-use tools (Borland C++ compiler 5.5.1,
OpenWatcom v2 and Perl). All build tools to deterministically reproduce
part.exe are included. RPM is a freeware hard disk partition editor, disk
cloning utility, and boot manager, that gives a high level of control for
creating multi-boot systems.

![RPM GUI][rpm-gui]

![RPM CLI][rpm-cli]

_LEGAL DISCLAIMER_: the source code for RPM can no longer be found on the web.
However, it used to be publicly available at the original author's website, as
shown by this now gone
[link](http://web.archive.org/web/20180129054843/http://www.ranish.com/part/)
saved by the [Wayback Machine](https://archive.org/web/web.php).
Emanuele Giacomelli tried
contacting the original author before releasing, but he got no reply.

The main goal of this repository is to prevent this good, highly educational
piece of software from vanishing as time passes. While it is less relevant in
the era of UEFI and GPT, this program still has some uses and, more
importantly, provides a fantastic playground for people interested in
low-level, bare metal programming. As an example, this is one of those
programs that handle switching to protected mode by themselves.

## How to build

On Linux i386 or Linux amd64 (or on Windows WSL2), run the command
`2.46p/compile.sh`. The output file is *2.46p/part.exe* . You can also build
version *2.44p* similarly, by running `2.44p/compile.sh`. The build is
deterministic and hermetic, all the build tools (C compiler, assembler and
linker, shell) are included in the repository. There is no need to install
anything.

Alternatively, if you have a non-x86 Linux system, install QEMU and set up
binfmt_misc to make it run qemu-i386, and run the command above. (This is
untested.)

Alternatively, if you have macOS with Docker installed, run this command in
the pts-ranish-rpm-port repository directory: `docker load -i dockerimg.tar`
(If that doesn't work, run `docker build -t
pts-ranish-rpm-port-busybox .` instead.) Then run this command to rebuild (as many
times as needed):
`docker run -v //"$PWD":/workdir --rm --net=none --pid=host --uts=host -i pts-ranish-rpm-port-busybox 2.46p/compile.sh`.
The commands above also work on Linux, but on Linux there is a simpler way
to build pts-ranish-rpm-port, without Docker (see above).

Alternatively, if you have Windows with Docker installed, run this command
in the pts-ranish-rpm-port repository directory: `docker load -i dockerimg.tar`.
Then run this command to rebuild (as many times as needed):
`docker run -v "%CD%":/workdir --rm --net=none -i pts-ranish-rpm-port-busybox 2.46p/compile.sh`.

## How to install and use

Do any one of the following:

* If you don't want to boot using it, run *part.exe* on DOS, Windows 95 or
  Windows 98.
* As a safe option, run *part.exe* on DOS, Windows 95 or Windows 98, and
  press key *A* to install to floppy, and then boot from floppy.
* Creating a bootable Windows 95 or 98 FAT filesystem on HDD, rename
  *io.sys* to *winboot.sys*, and copy *part.exe* to *io.sys*. (This may ruin
  your regular boot, so prepare a boot floppy, and back up your data first.)
* Add easier boot option, using a FreeDOS boot sector.

## License

The original code by Mikhail Ranish (version 2.40) and Muthu Kumar (version
2.44) didn't come with a license. Emanuele Giacomelli's original work
(versions 2.45 and 2.46) and Peter Szabo's porting work is distributed under
the MIT license.

## How to use

![RPM GUI][rpm-gui]

![RPM CLI][rpm-cli]

### Command line options

The `/MBS`, `/MBL`, `/CMS` and `/CML` switches are used to save or load either
the MBR or CMOS data to or from a file. All of them take an extra `/F` options
which specifies the file used as the target of a store operation or as the
source for a load operation.

Additionally, `/CML` accepts a `/T` switch, which defines how the date/time
information within CMOS memory must be handled:

* if `/T` is not given, the current CMOS date/time is preserved (i.e. the
  system time is not changed);
* if `/T:` is given (that is, the option is followed by an empty date/time)
  the time information that were saved in the CMOS file are restored,
  effectively bringing the system time back to the value when the backup was
  taken;
* if `/T` is followed by a full date/time specifier, that value is written to
  the CMOS as is, there is no notion of UTC or local timezone.

### GUI options

The `L` or `S` keys will bring on the MBR save/load dialog. Both keys are
equivalent, as the exact operation is determined by the chosen dialog button.
Type the filename from which the MBR should be loaded (or stored) and then
navigate to the appropriate button. Confirm with enter.

![RPM MBR DIALOG][rpm-mbr-dlg]

The `M` key will bring on the CMOS save/load dialog. Just as the command-line
version, when loading CMOS data the user must select how to handle date/time,
by choosing one of the provided options.

![RPM CMOS DIALOG][rpm-cmos-dlg]

[rpm-gui]: docs/rpm-gui.png
[rpm-cli]: docs/rpm-cli.png
[rpm-mbr-dlg]: docs/rpm-mbr-dlg.png
[rpm-cmos-dlg]: docs/rpm-cmos-dlg.png

CMOS save/restore was meant as a simple ways to backup the current BIOS
configuration before experimenting with settings or changing the battery.
However, while it works well with some BIOSes, it totally fails with others.
It is important to test it on a system-by-system basis before relying on it to
produce usable backups.

## History

### Version 2.37.11

Published on 1998-09-15. Written by Mikhail Ranish.

The documentation is in [2.37.11/README.txt].

part.exe is a DOS MZ .exe (working on a 8086 or later CPU). To run it, you
have to boot DOS first.

Source was code published under public domain. It could be built with Turbo
C++ 3.0 and Turbo Assember (TASM) 3.1 to a DOS MZ .exe (working on a 8086 or
later CPU).

[pts-ranish-rpm-port](https://github.com/pts/pts-ranish-rpm-port) contains a
copy of version 2.37.11 source code and binary release in directory
[2.37.11/]. There have been no attempts to rebuild the [original
part.exe](2.37.11/part.exe.orig) on Linux.

### Version 2.40

Published on 2001-02-08 by Mikhail Ranish. Written by Mikhail Ranish and
Muthu Kumar. This is the last version by Mikhail Ranish.

The documentation is in [2.40/README.txt].

Changes since version 2.37.11:

* The command-line tool and the boot code has been merged to a single
  executable part.exe, which can be run from DOS (with CPU 386 or later) or
  booted directly (without booting DOS) using the provided MBR and FAT boot
  sector loader code.
* Support for 30 primary partition has been removed, now it only supports
  4 primary partitions.
* Many other changes.
* Muthu Kumar has started working on the Ranish Partition Manager.

Source code of version 2.40 was never published.

[pts-ranish-rpm-port](https://github.com/pts/pts-ranish-rpm-port)
contains a copy of version 2.40 (without the source code) in directory
[2.40/].

### Version 2.44 Beta

Published on 2002-06-09 by Muthu Kumar. Written by Muthu Kumar. This is the
last version by Muthu Kumar.

The documentation is in [2.44/README.txt].

Changes since version 2.40:

* Buffer size has been increased to investigate reported crashes on some
  systems (laptops?) when users enter cylinder > max_cyl_value.
* Fixed a bug that prevented some OSes (FreeBSD to name one)
  from booting when /boot partitions was located above 8G.
* Added support for a maximum of 31 primary partitions.
* Added restoring of RPM's MBR in case it was overwritten by some other
  program (e.g. `fdisk /mbr`) or after a new OS installation.
* Added check for clash/overlap of a *new* partition (found in MBR/EMBR)
  before importing the newer partition into RPM partition table (the table
  used by RPM internally to store all the partition information).
* Added >128 GiB disk support but only upto 1.99 TiB. Untested.
* Made MBR row numbering changes in Partition Manager.

Version 2.44 was originally built on Win32 i386 (not amd64) using the
following tools:

* C compiler bcc32.exe: Borland C++ 5.0 for Win32
* assembler tasm.exe: Turbo Assembler 3.1
* linker tlink.exe: Turbo Link 7.1.30.0
* incremental build tool make.exe: Borland Make 4.0

[pts-ranish-rpm-port](https://github.com/pts/pts-ranish-rpm-port) contains a
copy of version 2.44 source code and binary release in directory [2.44/]. It
was rebuilt on Win32 i386 (not amd64) and also on Linux i386 or Linux amd64,
reproducing the [original part.exe](2.44/part.exe.orig), using the following
tools:

* C compiler bcc32.exe: Borland C++ 5.02 (in itas logo, it reports Borland
  C++ 5.2 for Win32)
* assembler tasm.exe: Turbo Assembler 3.1
* linker tlink.exe: Turbo Link 7.1.32.2
* incremental build tool make.exe: Borland Make 5.0
* emulator Wine on Linux to run bcc32.exe and make.exe
* emulator DOSBox on Linux to run tasm.exe and tlink.exe
* The build is run natively on Win32 i386 and in Docker containers on Linux.

[pts-ranish-rpm-port](https://github.com/pts/pts-ranish-rpm-port)
contains a copy of the version 2.44 source in directory
[2.44i/]. It is built on Linux i386 or Linux amd64, reproducing the
[original part.exe](2.44/part.exe.orig), using the following tools:

* C compiler bcc32.exe: Borland C++ 5.02 (in itas logo, it reports Borland
  C++ 5.2 for Win32)
* assembler tasm.exe: Turbo Assembler 3.0
* linker tlink.exe: Turbo Link 4.01
* Perl to patch assembly source files and the final part.exe
* emulator Wine on Linux to run bcc32.exe
* emulator [kvikdos](https://github.com/pts/kvikdos) (or
  [EMU2](https://github.com/dmsc/emu2)) on Linux to run tasm.exe and
  tlink.exe
* download script for the tools bcc32.exe, tasm.exe and tlink.exe

[pts-ranish-rpm-port](https://github.com/pts/pts-ranish-rpm-port)
contains a copy of the version 2.44 source in directory
[2.44p/]. It is built on Linux i386 or Linux amd64, producing a working
but different part.exe (because the C compiler is different)
using the following tools:

* C compiler bcc32: Borland C++ 5.5.1 for Win32, ported to Linux i386 host
* assembler wasm: OpenWatcom v2 2023-03-04 assembler
* linker wlink: OpenWatcom v2 2023-03-04 linker
* Perl to patch assembly source files and the final part.exe
* BusyBox shell and core utilities (such as cmp) for a deterministic and
  hermetic build
* All tools above are included as system-independent (statically linked)
  executable programs or a download script is provided.

### Version 2.46

Published on 2019-10-07 (with the latest documentation update on
2019-11-02). Written by Emanuele Giacomelli.

There is no separate documentation, use [2.44/README.txt] and the list of
changes below.

Changes since version 2.44:

* Added the ability to save and restore the entire MBR to file, which was
  unimplemented in the original code (the corresponding keyboard shortcuts
  returned a "not implemented" error).
* Added the ability to save and restore the CMOS data (the information
  stored in the real time clock memory). This only covers the first 128
  bytes of such data.
* Added command line versions of the operations above.
* Changed the build system so that it runs on Linux i386, Linux amd64 and in
  Docker.
* Fixed some bugs.

Version 2.46 was developed in GitHub repo
[binary-manu/rpm](https://github.com/binary-manu/rpm), then migrated to
Codeberg repo [binary-manu/rpm](https://codeberg.org/binary-manu/rpm). As
part of the migration, the version number was bumped to 2.47, and the URL in
part.exe was changed, without any change in functionality. This branch is
ignored in pts-ranish-rpm-port.

[pts-ranish-rpm-port](https://github.com/pts/pts-ranish-rpm-port) contains a
copy of version 2.46 source code and binary release in directory [2.46/]. It
was built on Win32 i386 (not amd64) and also on Linux i386 or Linux amd64,
reproducing the [original part.exe](2.46/part.exe.orig), using the following
tools:

* C compiler bcc32.exe: Borland C++ 5.02 (in itas logo, it reports Borland
  C++ 5.2 for Win32)
* assembler tasm.exe: Turbo Assembler 3.1
* linker tlink.exe: Turbo Link 7.1.32.2
* incremental build tool make.exe: Borland Make 5.0
* emulator Wine on Linux to run bcc32.exe and make.exe
* emulator DOSBox on Linux to run tasm.exe and tlink.exe
* The build is run natively on Win32 i386 and in Docker containers on Linux.

[pts-ranish-rpm-port](https://github.com/pts/pts-ranish-rpm-port)
contains a copy of the version 2.46 source in directory
[2.46i/]. It is built on Linux i386 or Linux amd64, reproducing the
[original part.exe](2.46/part.exe.orig), using the following tools:

* C compiler bcc32.exe: Borland C++ 5.02 (in its logo, it reports Borland
  C++ 5.2 for Win32)
* assembler tasm.exe: Turbo Assembler 3.0
* linker tlink.exe: Turbo Link 4.0
* emulator Wine on Linux to run bcc32.exe
* emulator [kvikdos](https://github.com/pts/kvikdos) (or
  [EMU2](https://github.com/dmsc/emu2)) on Linux to run tasm.exe and
  tlink.exe
* Perl to patch assembly source files and the final part.exe
* download script for the tools bcc32.exe, tasm.exe and tlink.exe

[pts-ranish-rpm-port](https://github.com/pts/pts-ranish-rpm-port)
contains a copy of the version 2.46 source in directory
[2.46p/]. It is built on Linux i386 or Linux amd64, producing a working
but different part.exe (because the C compiler is different)
using the following tools:

* C compiler bcc32: Borland C++ 5.5.1 for Win32, ported to Linux i386 host
* assembler wasm: OpenWatcom v2 2023-03-04 assembler
* linker wlink: OpenWatcom v2 2023-03-04 linker
* Perl to patch assembly source files and the final part.exe
* BusyBox shell and core utilities (such as cmp) for a deterministic and
  hermetic build
* All tools above are included as system-independent (statically linked)
  executable programs or a download script is provided.

The changes in [2.46p/] by Peter Szabo (published in 2026-03):

* Changed the build system to only use free-to-use tools:
  * Changed the C compiler to Borland C++ 5.5.1 freeware. (The previous C
    compiler, Borland C++ 5.02 was not free to use.)
  * Changed the linker and assembler to OpenWatcom v2 (also free to use).
  * Changed helper.c to a few short Perl scripts.
* Changed the build system so that it runs on Linux i386 and Linux amd64.
* No change in funcionality.
* part.exe has changed, because a different C compiler is used.
