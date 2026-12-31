
browser:     file format elf64-littleriscv
browser
architecture: riscv:rv64, flags 0x00000112:
EXEC_P, HAS_SYMS, D_PAGED
start address 0x0000000000010810

Program Header:
    PHDR off    0x0000000000000040 vaddr 0x0000000000010040 paddr 0x0000000000010040 align 2**3
         filesz 0x0000000000000230 memsz 0x0000000000000230 flags r--
  INTERP off    0x0000000000000270 vaddr 0x0000000000010270 paddr 0x0000000000010270 align 2**0
         filesz 0x0000000000000021 memsz 0x0000000000000021 flags r--
0x70000003 off    0x0000000000001081 vaddr 0x0000000000000000 paddr 0x0000000000000000 align 2**0
         filesz 0x0000000000000061 memsz 0x0000000000000000 flags r--
    LOAD off    0x0000000000000000 vaddr 0x0000000000010000 paddr 0x0000000000010000 align 2**12
         filesz 0x0000000000000d00 memsz 0x0000000000000d00 flags r-x
    LOAD off    0x0000000000000df0 vaddr 0x0000000000011df0 paddr 0x0000000000011df0 align 2**12
         filesz 0x0000000000000270 memsz 0x00000000000002d8 flags rw-
 DYNAMIC off    0x0000000000000e08 vaddr 0x0000000000011e08 paddr 0x0000000000011e08 align 2**3
         filesz 0x00000000000001e0 memsz 0x00000000000001e0 flags rw-
    NOTE off    0x0000000000000294 vaddr 0x0000000000010294 paddr 0x0000000000010294 align 2**2
         filesz 0x0000000000000020 memsz 0x0000000000000020 flags r--
EH_FRAME off    0x0000000000000c14 vaddr 0x0000000000010c14 paddr 0x0000000000010c14 align 2**2
         filesz 0x0000000000000034 memsz 0x0000000000000034 flags r--
   STACK off    0x0000000000000000 vaddr 0x0000000000000000 paddr 0x0000000000000000 align 2**4
         filesz 0x0000000000000000 memsz 0x0000000000000000 flags rwx
   RELRO off    0x0000000000000df0 vaddr 0x0000000000011df0 paddr 0x0000000000011df0 align 2**0
         filesz 0x0000000000000210 memsz 0x0000000000000210 flags r--

Dynamic Section:
  NEEDED               libc.so.6
  PREINIT_ARRAY        0x0000000000011df0
  PREINIT_ARRAYSZ      0x0000000000000008
  INIT_ARRAY           0x0000000000011df8
  INIT_ARRAYSZ         0x0000000000000008
  FINI_ARRAY           0x0000000000011e00
  FINI_ARRAYSZ         0x0000000000000008
  HASH                 0x00000000000102b8
  GNU_HASH             0x0000000000010310
  STRTAB               0x00000000000104f8
  SYMTAB               0x0000000000010378
  STRSZ                0x00000000000000a1
  SYMENT               0x0000000000000018
  DEBUG                0x0000000000000000
  PLTGOT               0x0000000000011ff0
  PLTRELSZ             0x0000000000000108
  PLTREL               0x0000000000000007
  JMPREL               0x0000000000010638
  RELA                 0x00000000000105f0
  RELASZ               0x0000000000000150
  RELAENT              0x0000000000000018
  VERNEED              0x00000000000105c0
  VERNEEDNUM           0x0000000000000001
  VERSYM               0x000000000001059a

Version References:
  required from libc.so.6:
    0x069691b4 0x00 03 GLIBC_2.34
    0x06969187 0x00 02 GLIBC_2.27

Sections:
Idx Name          Size      VMA               LMA               File off  Algn
  0 .interp       00000021  0000000000010270  0000000000010270  00000270  2**0
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  1 .note.ABI-tag 00000020  0000000000010294  0000000000010294  00000294  2**2
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  2 .hash         00000054  00000000000102b8  00000000000102b8  000002b8  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  3 .gnu.hash     00000068  0000000000010310  0000000000010310  00000310  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  4 .dynsym       00000180  0000000000010378  0000000000010378  00000378  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  5 .dynstr       000000a1  00000000000104f8  00000000000104f8  000004f8  2**0
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  6 .gnu.version  00000020  000000000001059a  000000000001059a  0000059a  2**1
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  7 .gnu.version_r 00000030  00000000000105c0  00000000000105c0  000005c0  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  8 .rela.dyn     00000048  00000000000105f0  00000000000105f0  000005f0  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  9 .rela.plt     00000108  0000000000010638  0000000000010638  00000638  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
 10 .plt          000000d0  0000000000010740  0000000000010740  00000740  2**4
                  CONTENTS, ALLOC, LOAD, READONLY, CODE
 11 .text         0000030c  0000000000010810  0000000000010810  00000810  2**2
                  CONTENTS, ALLOC, LOAD, READONLY, CODE
 12 .rodata       000000f3  0000000000010b20  0000000000010b20  00000b20  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
 13 .eh_frame_hdr 00000034  0000000000010c14  0000000000010c14  00000c14  2**2
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
 14 .eh_frame     000000b8  0000000000010c48  0000000000010c48  00000c48  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
 15 .preinit_array 00000008  0000000000011df0  0000000000011df0  00000df0  2**0
                  CONTENTS, ALLOC, LOAD, DATA
 16 .init_array   00000008  0000000000011df8  0000000000011df8  00000df8  2**3
                  CONTENTS, ALLOC, LOAD, DATA
 17 .fini_array   00000008  0000000000011e00  0000000000011e00  00000e00  2**3
                  CONTENTS, ALLOC, LOAD, DATA
 18 .dynamic      000001e0  0000000000011e08  0000000000011e08  00000e08  2**3
                  CONTENTS, ALLOC, LOAD, DATA
 19 .got          00000008  0000000000011fe8  0000000000011fe8  00000fe8  2**3
                  CONTENTS, ALLOC, LOAD, DATA
 20 .got.plt      00000068  0000000000011ff0  0000000000011ff0  00000ff0  2**3
                  CONTENTS, ALLOC, LOAD, DATA
 21 .sdata        00000008  0000000000012058  0000000000012058  00001058  2**3
                  CONTENTS, ALLOC, LOAD, DATA
 22 .sbss         0000000c  0000000000012060  0000000000012060  00001060  2**3
                  ALLOC
 23 .bss          00000058  0000000000012070  0000000000012070  00001060  2**3
                  ALLOC
 24 .comment      00000021  0000000000000000  0000000000000000  00001060  2**0
                  CONTENTS, READONLY
 25 .riscv.attributes 00000061  0000000000000000  0000000000000000  00001081  2**0
                  CONTENTS, READONLY
 26 .debug_aranges 00000030  0000000000000000  0000000000000000  000010e2  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
 27 .debug_info   000004d7  0000000000000000  0000000000000000  00001112  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
 28 .debug_abbrev 00000202  0000000000000000  0000000000000000  000015e9  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
 29 .debug_line   000001c2  0000000000000000  0000000000000000  000017eb  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
 30 .debug_str    0000034d  0000000000000000  0000000000000000  000019ad  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
 31 .debug_line_str 000000d8  0000000000000000  0000000000000000  00001cfa  2**0
                  CONTENTS, READONLY, DEBUGGING, OCTETS
SYMBOL TABLE:
0000000000010270 l    d  .interp	0000000000000000              .interp
0000000000010294 l    d  .note.ABI-tag	0000000000000000              .note.ABI-tag
00000000000102b8 l    d  .hash	0000000000000000              .hash
0000000000010310 l    d  .gnu.hash	0000000000000000              .gnu.hash
0000000000010378 l    d  .dynsym	0000000000000000              .dynsym
00000000000104f8 l    d  .dynstr	0000000000000000              .dynstr
000000000001059a l    d  .gnu.version	0000000000000000              .gnu.version
00000000000105c0 l    d  .gnu.version_r	0000000000000000              .gnu.version_r
00000000000105f0 l    d  .rela.dyn	0000000000000000              .rela.dyn
0000000000010638 l    d  .rela.plt	0000000000000000              .rela.plt
0000000000010740 l    d  .plt	0000000000000000              .plt
0000000000010810 l    d  .text	0000000000000000              .text
0000000000010b20 l    d  .rodata	0000000000000000              .rodata
0000000000010c14 l    d  .eh_frame_hdr	0000000000000000              .eh_frame_hdr
0000000000010c48 l    d  .eh_frame	0000000000000000              .eh_frame
0000000000011df0 l    d  .preinit_array	0000000000000000              .preinit_array
0000000000011df8 l    d  .init_array	0000000000000000              .init_array
0000000000011e00 l    d  .fini_array	0000000000000000              .fini_array
0000000000011e08 l    d  .dynamic	0000000000000000              .dynamic
0000000000011fe8 l    d  .got	0000000000000000              .got
0000000000011ff0 l    d  .got.plt	0000000000000000              .got.plt
0000000000012058 l    d  .sdata	0000000000000000              .sdata
0000000000012060 l    d  .sbss	0000000000000000              .sbss
0000000000012070 l    d  .bss	0000000000000000              .bss
0000000000000000 l    d  .comment	0000000000000000              .comment
0000000000000000 l    d  .riscv.attributes	0000000000000000              .riscv.attributes
0000000000000000 l    d  .debug_aranges	0000000000000000              .debug_aranges
0000000000000000 l    d  .debug_info	0000000000000000              .debug_info
0000000000000000 l    d  .debug_abbrev	0000000000000000              .debug_abbrev
0000000000000000 l    d  .debug_line	0000000000000000              .debug_line
0000000000000000 l    d  .debug_str	0000000000000000              .debug_str
0000000000000000 l    d  .debug_line_str	0000000000000000              .debug_line_str
0000000000000000 l    df *ABS*	0000000000000000              abi-note.c
0000000000010294 l     O .note.ABI-tag	0000000000000020              __abi_tag
0000000000000000 l    df *ABS*	0000000000000000              start.o
0000000000010844 l       .text	0000000000000000              load_gp
0000000000010840 l       .text	0000000000000000              __wrap_main
0000000000000000 l    df *ABS*	0000000000000000              init.c
0000000000000000 l    df *ABS*	0000000000000000              static-reloc.c
0000000000000000 l    df *ABS*	0000000000000000              crtstuff.c
0000000000010854 l     F .text	0000000000000000              deregister_tm_clones
000000000001087c l     F .text	0000000000000000              register_tm_clones
00000000000108b8 l     F .text	0000000000000000              __do_global_dtors_aux
0000000000012088 l     O .bss	0000000000000001              completed.0
0000000000011e00 l     O .fini_array	0000000000000000              __do_global_dtors_aux_fini_array_entry
00000000000108e8 l     F .text	0000000000000000              frame_dummy
0000000000011df8 l     O .init_array	0000000000000000              __frame_dummy_init_array_entry
0000000000000000 l    df *ABS*	0000000000000000              browser.c
0000000000000000 l    df *ABS*	0000000000000000              crtstuff.c
0000000000010cfc l     O .eh_frame	0000000000000000              __FRAME_END__
0000000000010740 l     O .plt	0000000000000000              _PROCEDURE_LINKAGE_TABLE_
0000000000011e08 l     O .dynamic	0000000000000000              _DYNAMIC
0000000000010c14 l       .eh_frame_hdr	0000000000000000              __GNU_EH_FRAME_HDR
0000000000011fe8 l     O .got	0000000000000000              _GLOBAL_OFFSET_TABLE_
0000000000012070 g     O .bss	0000000000000008              stdin@GLIBC_2.27
0000000000010760       F *UND*	0000000000000000              __libc_start_main@GLIBC_2.34
0000000000012058  w      .sdata	0000000000000000              data_start
0000000000010770       F *UND*	0000000000000000              fwrite@GLIBC_2.27
00000000000120c8 g       .bss	0000000000000000              __BSS_END__
0000000000010780       F *UND*	0000000000000000              isatty@GLIBC_2.27
0000000000012060 g       .sdata	0000000000000000              _edata
0000000000012058 g       .sdata	0000000000000000              __SDATA_BEGIN__
0000000000012058 g       .sdata	0000000000000000              __DATA_BEGIN__
0000000000010790       F *UND*	0000000000000000              fflush@GLIBC_2.27
00000000000107a0       F *UND*	0000000000000000              strcpy@GLIBC_2.27
0000000000012058 g       .sdata	0000000000000000              __data_start
0000000000010924 g     F .text	000000000000015c              do_prompt
0000000000012058 g     O .sdata	0000000000000000              .hidden __dso_handle
0000000000010b20 g     O .rodata	0000000000000004              _IO_stdin_used
00000000000107b0       F *UND*	0000000000000000              fgets@GLIBC_2.27
00000000000120c8 g       .bss	0000000000000000              _end
0000000000010850 g     F .text	0000000000000004              .hidden _dl_relocate_static_pie
0000000000010810 g     F .text	0000000000000030              _start
00000000000108ec g     F .text	0000000000000038              do_response
0000000000012858 g       *ABS*	0000000000000000              __global_pointer$
0000000000012068 g     O .sbss	0000000000000004              i
00000000000107c0       F *UND*	0000000000000000              puts@GLIBC_2.27
0000000000012060 g       .sbss	0000000000000000              __bss_start
0000000000010a80 g     F .text	000000000000009c              main
00000000000107d0       F *UND*	0000000000000000              exit@GLIBC_2.27
00000000000107e0       F *UND*	0000000000000000              printf@GLIBC_2.27
0000000000012078 g     O .bss	0000000000000008              stderr@GLIBC_2.27
0000000000012090 g     O .bss	0000000000000032              URL_Buffer
0000000000012058 g     O .sdata	0000000000000000              .hidden __TMC_END__
0000000000012060 g     O .sbss	0000000000000008              Tty_Mod
00000000000107f0       F *UND*	0000000000000000              strcmp@GLIBC_2.27
0000000000012080 g     O .bss	0000000000000008              stdout@GLIBC_2.27
0000000000010800       F *UND*	0000000000000000              __ctype_b_loc@GLIBC_2.27



Disassembly of section .plt:

0000000000010740 <_PROCEDURE_LINKAGE_TABLE_>:
   10740:	97 23 00 00 33 03 c3 41 03 be 03 8b 13 03 43 fd     .#..3..A......C.
   10750:	93 82 03 8b 13 53 13 00 83 b2 82 00 67 00 0e 00     .....S......g...

0000000000010760 <__libc_start_main@plt>:
   10760:	00002e17          	auipc	t3,0x2
   10764:	8a0e3e03          	ld	t3,-1888(t3) # 12000 <__libc_start_main@GLIBC_2.34>
   10768:	000e0367          	jalr	t1,t3
   1076c:	00000013          	nop

0000000000010770 <fwrite@plt>:
   10770:	00002e17          	auipc	t3,0x2
   10774:	898e3e03          	ld	t3,-1896(t3) # 12008 <fwrite@GLIBC_2.27>
   10778:	000e0367          	jalr	t1,t3
   1077c:	00000013          	nop

0000000000010780 <isatty@plt>:
   10780:	00002e17          	auipc	t3,0x2
   10784:	890e3e03          	ld	t3,-1904(t3) # 12010 <isatty@GLIBC_2.27>
   10788:	000e0367          	jalr	t1,t3
   1078c:	00000013          	nop

0000000000010790 <fflush@plt>:
   10790:	00002e17          	auipc	t3,0x2
   10794:	888e3e03          	ld	t3,-1912(t3) # 12018 <fflush@GLIBC_2.27>
   10798:	000e0367          	jalr	t1,t3
   1079c:	00000013          	nop

00000000000107a0 <strcpy@plt>:
   107a0:	00002e17          	auipc	t3,0x2
   107a4:	880e3e03          	ld	t3,-1920(t3) # 12020 <strcpy@GLIBC_2.27>
   107a8:	000e0367          	jalr	t1,t3
   107ac:	00000013          	nop

00000000000107b0 <fgets@plt>:
   107b0:	00002e17          	auipc	t3,0x2
   107b4:	878e3e03          	ld	t3,-1928(t3) # 12028 <fgets@GLIBC_2.27>
   107b8:	000e0367          	jalr	t1,t3
   107bc:	00000013          	nop

00000000000107c0 <puts@plt>:
   107c0:	00002e17          	auipc	t3,0x2
   107c4:	870e3e03          	ld	t3,-1936(t3) # 12030 <puts@GLIBC_2.27>
   107c8:	000e0367          	jalr	t1,t3
   107cc:	00000013          	nop

00000000000107d0 <exit@plt>:
   107d0:	00002e17          	auipc	t3,0x2
   107d4:	868e3e03          	ld	t3,-1944(t3) # 12038 <exit@GLIBC_2.27>
   107d8:	000e0367          	jalr	t1,t3
   107dc:	00000013          	nop

00000000000107e0 <printf@plt>:
   107e0:	00002e17          	auipc	t3,0x2
   107e4:	860e3e03          	ld	t3,-1952(t3) # 12040 <printf@GLIBC_2.27>
   107e8:	000e0367          	jalr	t1,t3
   107ec:	00000013          	nop

00000000000107f0 <strcmp@plt>:
   107f0:	00002e17          	auipc	t3,0x2
   107f4:	858e3e03          	ld	t3,-1960(t3) # 12048 <strcmp@GLIBC_2.27>
   107f8:	000e0367          	jalr	t1,t3
   107fc:	00000013          	nop

0000000000010800 <__ctype_b_loc@plt>:
   10800:	00002e17          	auipc	t3,0x2
   10804:	850e3e03          	ld	t3,-1968(t3) # 12050 <__ctype_b_loc@GLIBC_2.27>
   10808:	000e0367          	jalr	t1,t3
   1080c:	00000013          	nop

Disassembly of section .text:

0000000000010810 <_start>:
_start():
   10810:	034000ef          	jal	10844 <load_gp>
   10814:	00050793          	mv	a5,a0
   10818:	00000517          	auipc	a0,0x0
   1081c:	02850513          	addi	a0,a0,40 # 10840 <__wrap_main>
   10820:	00013583          	ld	a1,0(sp)
   10824:	00810613          	addi	a2,sp,8
   10828:	ff017113          	andi	sp,sp,-16
   1082c:	00000693          	li	a3,0
   10830:	00000713          	li	a4,0
   10834:	00010813          	mv	a6,sp
   10838:	f29ff0ef          	jal	10760 <__libc_start_main@plt>
   1083c:	00100073          	ebreak

0000000000010840 <__wrap_main>:
__wrap_main():
   10840:	2400006f          	j	10a80 <main>

0000000000010844 <load_gp>:
load_gp():
   10844:	00002197          	auipc	gp,0x2
   10848:	01418193          	addi	gp,gp,20 # 12858 <__global_pointer$>
   1084c:	00008067          	ret

0000000000010850 <_dl_relocate_static_pie>:
_dl_relocate_static_pie():
   10850:	00008067          	ret

0000000000010854 <deregister_tm_clones>:
deregister_tm_clones():
   10854:	00012537          	lui	a0,0x12
   10858:	00012737          	lui	a4,0x12
   1085c:	05850793          	addi	a5,a0,88 # 12058 <__TMC_END__>
   10860:	05870713          	addi	a4,a4,88 # 12058 <__TMC_END__>
   10864:	00f70a63          	beq	a4,a5,10878 <deregister_tm_clones+0x24>
   10868:	00000793          	li	a5,0
   1086c:	00078663          	beqz	a5,10878 <deregister_tm_clones+0x24>
   10870:	05850513          	addi	a0,a0,88
   10874:	00078067          	jr	a5
   10878:	00008067          	ret

000000000001087c <register_tm_clones>:
register_tm_clones():
   1087c:	00012537          	lui	a0,0x12
   10880:	05850793          	addi	a5,a0,88 # 12058 <__TMC_END__>
   10884:	00012737          	lui	a4,0x12
   10888:	05870593          	addi	a1,a4,88 # 12058 <__TMC_END__>
   1088c:	40f585b3          	sub	a1,a1,a5
   10890:	4035d793          	srai	a5,a1,0x3
   10894:	03f5d593          	srli	a1,a1,0x3f
   10898:	00f585b3          	add	a1,a1,a5
   1089c:	4015d593          	srai	a1,a1,0x1
   108a0:	00058a63          	beqz	a1,108b4 <register_tm_clones+0x38>
   108a4:	00000793          	li	a5,0
   108a8:	00078663          	beqz	a5,108b4 <register_tm_clones+0x38>
   108ac:	05850513          	addi	a0,a0,88
   108b0:	00078067          	jr	a5
   108b4:	00008067          	ret

00000000000108b8 <__do_global_dtors_aux>:
__do_global_dtors_aux():
   108b8:	ff010113          	addi	sp,sp,-16
   108bc:	00813023          	sd	s0,0(sp)
   108c0:	8301c783          	lbu	a5,-2000(gp) # 12088 <completed.0>
   108c4:	00113423          	sd	ra,8(sp)
   108c8:	00079863          	bnez	a5,108d8 <__do_global_dtors_aux+0x20>
   108cc:	f89ff0ef          	jal	10854 <deregister_tm_clones>
   108d0:	00100793          	li	a5,1
   108d4:	82f18823          	sb	a5,-2000(gp) # 12088 <completed.0>
   108d8:	00813083          	ld	ra,8(sp)
   108dc:	00013403          	ld	s0,0(sp)
   108e0:	01010113          	addi	sp,sp,16
   108e4:	00008067          	ret

00000000000108e8 <frame_dummy>:
frame_dummy():
   108e8:	f95ff06f          	j	1087c <register_tm_clones>

00000000000108ec <do_response>:
do_response():
/root/./out/mm3538/browser.c:16
   108ec:	fe010113          	addi	sp,sp,-32
   108f0:	00113c23          	sd	ra,24(sp)
   108f4:	00813823          	sd	s0,16(sp)
   108f8:	02010413          	addi	s0,sp,32
   108fc:	fea43423          	sd	a0,-24(s0)
/root/./out/mm3538/browser.c:17
   10900:	000127b7          	lui	a5,0x12
   10904:	0607b783          	ld	a5,96(a5) # 12060 <Tty_Mod>
   10908:	fe843603          	ld	a2,-24(s0)
   1090c:	00078593          	mv	a1,a5
   10910:	000117b7          	lui	a5,0x11
   10914:	b2878513          	addi	a0,a5,-1240 # 10b28 <_IO_stdin_used+0x8>
   10918:	ec9ff0ef          	jal	107e0 <printf@plt>
/root/./out/mm3538/browser.c:18
   1091c:	00000513          	li	a0,0
   10920:	eb1ff0ef          	jal	107d0 <exit@plt>

0000000000010924 <do_prompt>:
do_prompt():
/root/./out/mm3538/browser.c:23
   10924:	fb010113          	addi	sp,sp,-80
   10928:	04113423          	sd	ra,72(sp)
   1092c:	04813023          	sd	s0,64(sp)
   10930:	05010413          	addi	s0,sp,80
/root/./out/mm3538/browser.c:25
   10934:	000117b7          	lui	a5,0x11
   10938:	b4878513          	addi	a0,a5,-1208 # 10b48 <_IO_stdin_used+0x28>
   1093c:	ea5ff0ef          	jal	107e0 <printf@plt>
/root/./out/mm3538/browser.c:26
   10940:	8281b783          	ld	a5,-2008(gp) # 12080 <stdout@GLIBC_2.27>
   10944:	00078513          	mv	a0,a5
   10948:	e49ff0ef          	jal	10790 <fflush@plt>
/root/./out/mm3538/browser.c:27
   1094c:	8181b703          	ld	a4,-2024(gp) # 12070 <stdin@GLIBC_2.27>
   10950:	fb840793          	addi	a5,s0,-72
   10954:	00070613          	mv	a2,a4
   10958:	1f400593          	li	a1,500
   1095c:	00078513          	mv	a0,a5
   10960:	e51ff0ef          	jal	107b0 <fgets@plt>
   10964:	00050793          	mv	a5,a0
/root/./out/mm3538/browser.c:27 (discriminator 1)
   10968:	00079c63          	bnez	a5,10980 <do_prompt+0x5c>
/root/./out/mm3538/browser.c:28
   1096c:	000117b7          	lui	a5,0x11
   10970:	b6078513          	addi	a0,a5,-1184 # 10b60 <_IO_stdin_used+0x40>
   10974:	e4dff0ef          	jal	107c0 <puts@plt>
/root/./out/mm3538/browser.c:29
   10978:	00100513          	li	a0,1
   1097c:	e55ff0ef          	jal	107d0 <exit@plt>
/root/./out/mm3538/browser.c:32
   10980:	8001a823          	sw	zero,-2032(gp) # 12068 <i>
/root/./out/mm3538/browser.c:33
   10984:	0140006f          	j	10998 <do_prompt+0x74>
/root/./out/mm3538/browser.c:34
   10988:	8101a783          	lw	a5,-2032(gp) # 12068 <i>
   1098c:	0017879b          	addiw	a5,a5,1
   10990:	0007871b          	sext.w	a4,a5
   10994:	80e1a823          	sw	a4,-2032(gp) # 12068 <i>
/root/./out/mm3538/browser.c:33
   10998:	e69ff0ef          	jal	10800 <__ctype_b_loc@plt>
   1099c:	00050793          	mv	a5,a0
/root/./out/mm3538/browser.c:33 (discriminator 1)
   109a0:	0007b703          	ld	a4,0(a5)
   109a4:	8101a783          	lw	a5,-2032(gp) # 12068 <i>
   109a8:	ff078793          	addi	a5,a5,-16
   109ac:	008787b3          	add	a5,a5,s0
   109b0:	fc87c783          	lbu	a5,-56(a5)
   109b4:	00179793          	slli	a5,a5,0x1
   109b8:	00f707b3          	add	a5,a4,a5
   109bc:	0007d783          	lhu	a5,0(a5)
   109c0:	0007871b          	sext.w	a4,a5
   109c4:	000027b7          	lui	a5,0x2
   109c8:	00f777b3          	and	a5,a4,a5
   109cc:	0007879b          	sext.w	a5,a5
   109d0:	00079c63          	bnez	a5,109e8 <do_prompt+0xc4>
   109d4:	8101a783          	lw	a5,-2032(gp) # 12068 <i>
   109d8:	ff078793          	addi	a5,a5,-16 # 1ff0 <__abi_tag-0xe2a4>
   109dc:	008787b3          	add	a5,a5,s0
   109e0:	fc87c783          	lbu	a5,-56(a5)
   109e4:	fa0792e3          	bnez	a5,10988 <do_prompt+0x64>
/root/./out/mm3538/browser.c:36
   109e8:	8101a783          	lw	a5,-2032(gp) # 12068 <i>
   109ec:	ff078793          	addi	a5,a5,-16
   109f0:	008787b3          	add	a5,a5,s0
   109f4:	fc078423          	sb	zero,-56(a5)
/root/./out/mm3538/browser.c:38
   109f8:	fb840713          	addi	a4,s0,-72
   109fc:	000117b7          	lui	a5,0x11
   10a00:	b7878593          	addi	a1,a5,-1160 # 10b78 <_IO_stdin_used+0x58>
   10a04:	00070513          	mv	a0,a4
   10a08:	de9ff0ef          	jal	107f0 <strcmp@plt>
   10a0c:	00050793          	mv	a5,a0
/root/./out/mm3538/browser.c:38 (discriminator 1)
   10a10:	04078063          	beqz	a5,10a50 <do_prompt+0x12c>
/root/./out/mm3538/browser.c:39
   10a14:	000127b7          	lui	a5,0x12
   10a18:	0607b783          	ld	a5,96(a5) # 12060 <Tty_Mod>
   10a1c:	fb840713          	addi	a4,s0,-72
   10a20:	00070613          	mv	a2,a4
   10a24:	00078593          	mv	a1,a5
   10a28:	000117b7          	lui	a5,0x11
   10a2c:	b8878513          	addi	a0,a5,-1144 # 10b88 <_IO_stdin_used+0x68>
   10a30:	db1ff0ef          	jal	107e0 <printf@plt>
/root/./out/mm3538/browser.c:41
   10a34:	000117b7          	lui	a5,0x11
   10a38:	b7878593          	addi	a1,a5,-1160 # 10b78 <_IO_stdin_used+0x58>
   10a3c:	000117b7          	lui	a5,0x11
   10a40:	bd078513          	addi	a0,a5,-1072 # 10bd0 <_IO_stdin_used+0xb0>
   10a44:	d9dff0ef          	jal	107e0 <printf@plt>
/root/./out/mm3538/browser.c:42
   10a48:	00200513          	li	a0,2
   10a4c:	d85ff0ef          	jal	107d0 <exit@plt>
/root/./out/mm3538/browser.c:44
   10a50:	fb840793          	addi	a5,s0,-72
   10a54:	00078593          	mv	a1,a5
   10a58:	000127b7          	lui	a5,0x12
   10a5c:	09078513          	addi	a0,a5,144 # 12090 <URL_Buffer>
   10a60:	d41ff0ef          	jal	107a0 <strcpy@plt>
/root/./out/mm3538/browser.c:45
   10a64:	000127b7          	lui	a5,0x12
   10a68:	09078793          	addi	a5,a5,144 # 12090 <URL_Buffer>
/root/./out/mm3538/browser.c:46
   10a6c:	00078513          	mv	a0,a5
   10a70:	04813083          	ld	ra,72(sp)
   10a74:	04013403          	ld	s0,64(sp)
   10a78:	05010113          	addi	sp,sp,80
   10a7c:	00008067          	ret

0000000000010a80 <main>:
main():
/root/./out/mm3538/browser.c:48
   10a80:	fd010113          	addi	sp,sp,-48
   10a84:	02113423          	sd	ra,40(sp)
   10a88:	02813023          	sd	s0,32(sp)
   10a8c:	03010413          	addi	s0,sp,48
   10a90:	00050793          	mv	a5,a0
   10a94:	fcb43823          	sd	a1,-48(s0)
   10a98:	fcf42e23          	sw	a5,-36(s0)
/root/./out/mm3538/browser.c:49
   10a9c:	00000513          	li	a0,0
   10aa0:	ce1ff0ef          	jal	10780 <isatty@plt>
   10aa4:	00050793          	mv	a5,a0
/root/./out/mm3538/browser.c:49 (discriminator 1)
   10aa8:	00078863          	beqz	a5,10ab8 <main+0x38>
   10aac:	000117b7          	lui	a5,0x11
   10ab0:	be878793          	addi	a5,a5,-1048 # 10be8 <_IO_stdin_used+0xc8>
   10ab4:	00c0006f          	j	10ac0 <main+0x40>
/root/./out/mm3538/browser.c:49 (discriminator 2)
   10ab8:	000117b7          	lui	a5,0x11
   10abc:	bf078793          	addi	a5,a5,-1040 # 10bf0 <_IO_stdin_used+0xd0>
/root/./out/mm3538/browser.c:49 (discriminator 4)
   10ac0:	00012737          	lui	a4,0x12
   10ac4:	06f73023          	sd	a5,96(a4) # 12060 <Tty_Mod>
/root/./out/mm3538/browser.c:50
   10ac8:	8201b783          	ld	a5,-2016(gp) # 12078 <stderr@GLIBC_2.27>
   10acc:	00078693          	mv	a3,a5
   10ad0:	01a00613          	li	a2,26
   10ad4:	00100593          	li	a1,1
   10ad8:	000117b7          	lui	a5,0x11
   10adc:	bf878513          	addi	a0,a5,-1032 # 10bf8 <_IO_stdin_used+0xd8>
   10ae0:	c91ff0ef          	jal	10770 <fwrite@plt>
/root/./out/mm3538/browser.c:52
   10ae4:	01556137          	lui	sp,0x1556
   10ae8:	d571011b          	addiw	sp,sp,-681 # 1555d57 <__global_pointer$+0x15434ff>
   10aec:	00c11113          	slli	sp,sp,0xc
   10af0:	94810113          	addi	sp,sp,-1720
/root/./out/mm3538/browser.c:57
   10af4:	e31ff0ef          	jal	10924 <do_prompt>
   10af8:	fea43423          	sd	a0,-24(s0)
/root/./out/mm3538/browser.c:58
   10afc:	fe843503          	ld	a0,-24(s0)
   10b00:	dedff0ef          	jal	108ec <do_response>
   10b04:	00000793          	li	a5,0
/root/./out/mm3538/browser.c:59
   10b08:	00078513          	mv	a0,a5
   10b0c:	02813083          	ld	ra,40(sp)
   10b10:	02013403          	ld	s0,32(sp)
   10b14:	03010113          	addi	sp,sp,48
   10b18:	00008067          	ret
