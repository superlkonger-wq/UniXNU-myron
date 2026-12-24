// SPDX-License-Identifier: BSD-2-Clause-Patent
// BootShim for Redmi K90 Pro Max (myron, SM8850) — UniXNU Phase 1 v2
// - Preserves x0 (ABL flattened DTB pointer) untouched into SEC
// - Paints top diagnostic Bar 0 (RED, y=0..39, 1200px) to Display_Reserved (0xFC800000)
// - Relocates SILICIUM_UEFI.fd to FD_BASE with full D-cache clean (dc cvac) & I-cache inv (ic iallu)
// - Records optional embedded UNXNFAT1 payload into 0xA70FF000 mailbox (UNXNRDK1)

_Head:
  adr   x1, _Payload    /* Set _Payload address */
  b     _Start          /* Jump to the real code */

#if REQUIRES_KERNEL_HEADER == 1
_StackBase:
  .quad FD_BASE         /* Text Offset */

_StackSize:
  .quad (_Payload - _Head) + FD_SIZE /* Complete shim and payload */
  .quad 0               /* Flags */
  .quad 0               /* Reserved */
  .quad 0               /* Reserved */
  .quad 0               /* Reserved */
  .ascii "ARM\x64"      /* ARM64 Magic */
  .long 0               /* Reserved */
#endif

_Start:
  /* Save _Payload (source FD base); x0 (ABL DTB) is NEVER modified */
  mov   x11, x1

  /* DIAG BAR 0 (RED 0xFFFF0000, y=0..39, 1200x40 = 48,000 pixels = 192,000 bytes)
     at Display_Reserved (0xFC800000). Proves ABL executed BootShim & FB refreshes live. */
  ldr   x9,  =0xFC800000
  ldr   x10, =0xFFFF0000FFFF0000
  ldr   x12, =192000
  add   x13, x9, x12
  mov   x14, x9
1:
  stp   x10, x10, [x14], #16
  cmp   x14, x13
  b.lo  1b

  /* Clean D-cache for Bar 0 so display DMA reads red immediately even if D-cache is on */
  dsb   sy
  mrs   x15, ctr_el0
  ubfx  x15, x15, #16, #4
  mov   x16, #4
  lsl   x15, x16, x15
  sub   x16, x15, #1
  bic   x14, x9, x16
2:
  dc    cvac, x14
  add   x14, x14, x15
  cmp   x14, x13
  b.lo  2b
  dsb   sy

  /* Copy SILICIUM_UEFI.fd from _Payload to FD_BASE if not already there */
  mov   x4, x11
  ldr   x5, =FD_BASE
  cmp   x4, x5
  beq   _Entry
  ldr   x6, =FD_SIZE

_CopyLoop:
  ldp   x2, x3, [x4], #16
  stp   x2, x3, [x5], #16
  subs  x6, x6, #16
  b.ne  _CopyLoop
  ldr   x5, =FD_BASE

_Entry:
  /* Clear/record optional embedded UNXNFAT1 mailbox at 0xA70FF000 (inside FD_Reserved) */
  ldr   x12, =0xA70FF000
  mov   x13, xzr
  str   x13, [x12]
  str   x13, [x12, #8]
  str   x13, [x12, #16]
  ldr   x14, =FD_SIZE
  add   x14, x11, x14
  ldr   x15, [x14]
  ldr   x16, =0x315441464E584E55  /* "UNXNFAT1" */
  cmp   x15, x16
  b.ne  _NoEmbeddedRd
  ldr   w17, [x14, #20]           /* chunk count */
  cbz   w17, _NoEmbeddedRd
  cmp   w17, #1024
  b.hi  _NoEmbeddedRd
  sub   w17, w17, #1
  add   x15, x14, #24
  add   x15, x15, x17, lsl #3
  ldr   w16, [x15]                /* last chunk offset */
  ldr   w17, [x15, #4]            /* last chunk length */
  add   x16, x16, x17
  add   x16, x16, #4095
  bic   x16, x16, #4095
  ldr   x15, =0x314B44524E584E55  /* "UNXNRDK1" */
  str   x15, [x12]
  str   x14, [x12, #8]
  str   x16, [x12, #16]
_NoEmbeddedRd:
  dc    cvac, x12
  dsb   sy

  /* Publish the copied FD instructions to PoC and invalidate I-cache before jumping */
  mrs   x9, ctr_el0
  ubfx  x9, x9, #16, #4
  mov   x10, #4
  lsl   x9, x10, x9
  sub   x10, x9, #1
  bic   x8, x5, x10
  ldr   x7, =FD_SIZE
  add   x7, x5, x7

_CleanLoop:
  dc    cvac, x8
  add   x8, x8, x9
  cmp   x8, x7
  b.lo  _CleanLoop
  dsb   sy
  ic    iallu
  dsb   sy
  isb
  br    x5

_Dead:
  b     _Dead

.text
.ltorg
.align 4

_Payload:
