//
// Copyright (c) 2011 - 2025, Arm Limited. All rights reserved.
// SPDX-License-Identifier: BSD-2-Clause-Patent
//
// UniXNU myron SEC entry:
// - Selects SP_EL1 (SPSel=1)
// - Paints DIAG BAR 1 (YELLOW, y=40..79) at Display_Reserved (0xFC800000)
// - Cleans and invalidates all D-cache levels before first RAM store
// - Preserves x0 (ABL DTB pointer) in gSecEntryArg0

#include <AsmMacroLib.h>

#include <Library/ArmLib.h>

//
// SCTRL_EL1 Bits
//
.set CTRL_SPAN_BIT, BIT23

ASM_FUNC (_ModuleEntryPoint)
  // Previous stage may enter with SPSel=0. Select SP_ELx first so SP_EL1 is set below.
  msr   SPSel, #1
  isb

  // Preserve x0 (ABL flattened DTB pointer) in callee-saved x20
  mov   x20, x0

  // DIAG BAR 1 (YELLOW 0xFFFFFF00, y=40..79, offset = 192000, len = 192000)
  // Proves BootShim copy + cache maintenance + br FD_BASE succeeded!
  ldr   x9,  =0xFC82EE00         /* 0xFC800000 + 40*1200*4 */
  ldr   x10, =0xFFFFFF00FFFFFF00
  ldr   x12, =192000
  add   x13, x9, x12
  mov   x14, x9
3:
  stp   x10, x10, [x14], #16
  cmp   x14, x13
  b.lo  3b

  dsb   sy
  mrs   x15, ctr_el0
  ubfx  x15, x15, #16, #4
  mov   x16, #4
  lsl   x15, x16, x15
  sub   x16, x15, #1
  bic   x14, x9, x16
4:
  dc    cvac, x14
  add   x14, x14, x15
  cmp   x14, x13
  b.lo  4b
  dsb   sy

  // Clean and invalidate every data cache level the previous stage filled
  bl    ASM_PFX (SecCleanInvalidateDataCacheAll)
  mov   x0, x20

  // Keep x0 for the platform (physical address of ABL's flattened DT)
  adr   x1, ASM_PFX (gSecEntryArg0)
  str   x0, [x1]

  // Do Platform Specific Initialization
  bl    ASM_PFX (PlatformAssemblyInitialize)

  // Disable SPAN
  EL1_OR_EL2 (x0)
1:mrs   x0, sctlr_el1
  orr   x0, x0, #CTRL_SPAN_BIT
  msr   sctlr_el1, x0
2:nop

  // Enable Floating Point
  bl    ASM_PFX (ArmEnableVFP)

  // Setup Exception Vector
  EL1_OR_EL2 (x0)
1:bl    ASM_PFX (SetupExceptionLevel1)
  b     ASM_PFX (MainEntryPoint)
2:bl    ASM_PFX (SetupExceptionLevel2)
  b     ASM_PFX (MainEntryPoint)

ASM_PFX (MainEntryPoint):
  // Get Stack Details
  MOV64 (x0, FixedPcdGet64 (PcdCPUCoresStackBase))
  MOV32 (x1, FixedPcdGet32 (PcdCPUCorePrimaryStackSize))

  // Set Stack End Address
  add   x2, x0, x1

  // Set Stack Pointer
  mov   sp, x2

  // Clear Stack
  mov   x3, xzr
0:stp   x3, x3, [x0], #16
  cmp   x0, x2
  b.lt  0b

  // Set Jump Location
  ldr   x0, =ASM_PFX (SecEntry)

  // Clear Frame Pointer
  mov   x29, xzr

  // Jump to C Code
  blr   x0

  // Do Infinite Spin
  b     .

  // First argument of the previous stage, written once at entry
  .align 3
  .global ASM_PFX (gSecEntryArg0)
ASM_PFX (gSecEntryArg0):
  .quad 0
