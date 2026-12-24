/**
  Copyright (c) 2011-2012, ARM Limited. All rights reserved.
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/PlatformSecLib.h>

// Entry argument (x0 = ABL flattened DTB pointer), saved by Sec/AArch64/ModuleEntryPoint.S
extern UINT64  gSecEntryArg0;

// Dynamic FDT-aware memory map builder in myronPkg/Library/MemoryMapLib
VOID
MyronPrepareMemoryMap (
  IN CONST VOID  *Fdt
  );

VOID
PlatformInitialize ()
{
  // NOTE: On SM8850 (Kaanapali / Canoe) under Gunyah EL2 hypervisor, touching Apps SMMU
  // (0x15000000) via ArmSmmuDetach() from EL1 triggers a synchronous external abort / halt.
  // Keep ABL's existing MDP/display SMMU streams intact (same as KMUIPRO/uefi-iceland).

  // Prepare the dynamic memory map from ABL's live FDT (maps ABL_FDT, ABL_Initrd, and
  // proven-free high DRAM before MemoryPeim turns on the MMU).
  MyronPrepareMemoryMap ((CONST VOID *)(UINTN)gSecEntryArg0);
}
