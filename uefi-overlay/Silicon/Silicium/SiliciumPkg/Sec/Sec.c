/**
  Copyright (c) 2011-2017, ARM Limited. All rights reserved.
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/PcdLib.h>
#include <Library/DebugLib.h>
#include <Library/PrePiLib.h>
#include <Library/DebugAgentLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/SerialPortLib.h>
#include <Library/PlatformSecLib.h>
#include <Library/PrePiHobListPointerLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/TimerLib.h>
#include <Library/HobLib.h>

#include "Sec.h"

// First argument (x0 = ABL flattened DTB pointer), saved by ModuleEntryPoint.S
extern UINT64  gSecEntryArg0;

// Helper.S: clean and invalidate every data cache level by set/way
extern VOID    SecCleanInvalidateDataCacheAll (VOID);

// Reserved top height for the 4 diagnostic color bars (4 x 40px = 160px)
#define DIAG_BAR_HEIGHT     40U
#define DIAG_BAR_TOP_RESERV 160U

typedef struct {
  UINT32  XPos;
  UINT32  YPos;
} SEC_FB_POS;

STATIC
VOID
DrawDiagBar (
  IN UINT32  BarIndex,
  IN UINT32  ArgbColor
  )
{
  EFI_MEMORY_REGION_DESCRIPTOR  FrameBufferRegion;
  UINT32                        Width;
  UINT32                        *Pixels;
  UINTN                         Count;

  ZeroMem (&FrameBufferRegion, sizeof (FrameBufferRegion));
  LocateMemoryRegionByName ("Display Reserved", &FrameBufferRegion);
  LocateMemoryRegionByName ("Display_Reserved", &FrameBufferRegion);
  if (FrameBufferRegion.Address == 0 || FrameBufferRegion.Length == 0) {
    return;
  }

  Width = FixedPcdGet32 (PcdFrameBufferWidth);
  if (Width == 0) {
    Width = 1200;
  }

  Pixels = (UINT32 *)(UINTN)(FrameBufferRegion.Address + (UINTN)BarIndex * DIAG_BAR_HEIGHT * Width * sizeof (UINT32));
  Count  = (UINTN)DIAG_BAR_HEIGHT * Width;
  SetMem32 (Pixels, Count * sizeof (UINT32), ArgbColor);
  WriteBackInvalidateDataCacheRange (Pixels, Count * sizeof (UINT32));
}

#ifndef MDEPKG_NDEBUG
STATIC
VOID
ClearFrameBuffer (VOID)
{
  EFI_MEMORY_REGION_DESCRIPTOR  FrameBufferRegion;
  UINT32                        Width;
  UINT32                        Height;
  UINTN                         TopBytes;
  UINTN                         ScreenBytes;
  SEC_FB_POS                    *Pos;

  ZeroMem (&FrameBufferRegion, sizeof (FrameBufferRegion));
  LocateMemoryRegionByName ("Display Reserved", &FrameBufferRegion);
  LocateMemoryRegionByName ("Display_Reserved", &FrameBufferRegion);

  if (FrameBufferRegion.Address != 0 && FrameBufferRegion.Length != 0) {
    Width       = FixedPcdGet32 (PcdFrameBufferWidth);
    Height      = FixedPcdGet32 (PcdFrameBufferHeight);
    TopBytes    = (UINTN)DIAG_BAR_TOP_RESERV * Width * sizeof (UINT32);
    ScreenBytes = (UINTN)Width * Height * sizeof (UINT32);

    // Clear only below the 4 top diagnostic color bars (y >= 160)
    if (ScreenBytes > TopBytes && ScreenBytes <= FrameBufferRegion.Length) {
      ZeroMem ((VOID *)(UINTN)(FrameBufferRegion.Address + TopBytes), ScreenBytes - TopBytes);
    }

    // Position FrameBufferSerialPortLib cursor below y = 160 (YPos=8 -> y=192 @ 2x scale)
    Pos = (SEC_FB_POS *)(UINTN)(FrameBufferRegion.Address + FrameBufferRegion.Length - sizeof (SEC_FB_POS));
    Pos->XPos = 0;
    Pos->YPos = 8;

    WriteBackInvalidateDataCacheRange ((VOID *)(UINTN)FrameBufferRegion.Address, FrameBufferRegion.Length);
  }
}

STATIC
VOID
PrintFirmwareVersion (VOID)
{
  // Clear Frame Buffer below diagnostic bars
  ClearFrameBuffer ();

  // Print UEFI Version Message
  DEBUG ((EFI_D_WARN, "\n"));
  DEBUG ((EFI_D_WARN, "Project Silicium for %a %a\n",            FixedPcdGetPtr (PcdSmbiosSystemManufacturer), FixedPcdGetPtr (PcdSmbiosSystemModel)));
  DEBUG ((EFI_D_WARN, "Firmware Version %s Build at %a on %a\n", PcdGetPtr (PcdFirmwareVersionString), __TIME__, __DATE__));
  DEBUG ((EFI_D_WARN, "SEC: Entry x0 (ABL FDT) = 0x%lx\n", gSecEntryArg0));
  DEBUG ((EFI_D_WARN, "\n"));
}
#endif

STATIC
EFI_STATUS
InitializeMemory (VOID)
{
  EFI_STATUS                    Status;
  EFI_MEMORY_REGION_DESCRIPTOR  UefiMemoryRegion;
  EFI_HOB_HANDOFF_INFO_TABLE   *HobList;

  ZeroMem (&UefiMemoryRegion, sizeof (UefiMemoryRegion));

  // Locate "DXE Heap" Memory Region
  LocateMemoryRegionByName ("DXE Heap", &UefiMemoryRegion);
  LocateMemoryRegionByName ("DXE_Heap", &UefiMemoryRegion);

  // Save UEFI Memory Details
  UINTN UefiMemoryBase = UefiMemoryRegion.Address;
  UINTN UefiMemorySize = UefiMemoryRegion.Length;

  // Verify UEFI Memory Base
  if (UefiMemoryBase == 0 && UefiMemorySize == 0) {
    DEBUG ((EFI_D_ERROR, "Failed to Locate \"DXE Heap\" Memory Region!\n"));
    return EFI_NOT_FOUND;
  }

  // Initialize HOB List
  HobList = HobConstructor ((VOID *)UefiMemoryBase, UefiMemorySize, (VOID *)UefiMemoryBase, (VOID *)(UefiMemoryBase + UefiMemorySize));
  PrePeiSetHobList (HobList);

  // Initialize MMU & Memory HOBs
  Status = MemoryPeim (UefiMemoryBase, UefiMemorySize);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "SEC: MemoryPeim failed: %r\n", Status));
    return Status;
  }

  // Build Stack HOB
  BuildStackHob (FixedPcdGet64 (PcdCPUCoresStackBase), FixedPcdGet32 (PcdCPUCorePrimaryStackSize));

  return EFI_SUCCESS;
}

STATIC
VOID
SecMain (VOID)
{
  EFI_STATUS Status;

  // Do Platform Specific Initialization (prepares live FDT memory map; skips SMMU detach on SM8850)
  PlatformInitialize ();

#ifndef MDEPKG_NDEBUG
  // Initialize Serial Port
  Status = SerialPortInitialize ();
  if (EFI_ERROR (Status)) {
    return;
  }

  // Print Firmware Version
  PrintFirmwareVersion ();

  // Initialize Debug Agent
  InitializeDebugAgent (DEBUG_AGENT_INIT_POSTMEM_SEC, NULL, NULL);
  SaveAndSetDebugTimerInterrupt (TRUE);
#endif

  // Initialize Memory & enable MMU
  Status = InitializeMemory ();
  if (EFI_ERROR (Status)) {
    // Paint MAGENTA on Bar 2 to indicate MemoryPeim/MMU failure
    DrawDiagBar (2, 0xFFFF00FF);
    return;
  }

  // DIAG BAR 2 (GREEN, y=80..119): MemoryPeim + ArmConfigureMmu (MMU ON) succeeded!
  DrawDiagBar (2, 0xFF00FF00);
  DEBUG ((EFI_D_WARN, "SEC: memory HOBs & MMU done\n"));

  // Build CPU HOB
  BuildCpuHob (ArmGetPhysicalAddressBits (), PcdGet8 (PcdPrePiCpuIoSize));

  // Set the Boot Mode
  SetBootMode (BOOT_WITH_DEFAULT_SETTINGS);

  // Initialize Platform HOBs
  Status = PlatformPeim ();
  DEBUG ((EFI_D_WARN, "SEC: platform HOBs done (%r)\n", Status));
  if (EFI_ERROR (Status)) {
    return;
  }

  // Publish incoming x0 (ABL flattened DTB physical address) for UniXNURamDiskDxe & DarwinBoot
  {
    UINT64  EntryArg = gSecEntryArg0;
    BuildGuidDataHob (&gSiliciumEntryArgHobGuid, &EntryArg, sizeof (EntryArg));
  }

  // Run Library Constructors
  ProcessLibraryConstructorList ();
  DEBUG ((EFI_D_WARN, "SEC: constructors done\n"));

  // Decompress all FVs
  Status = DecompressFirstFv ();
  DEBUG ((EFI_D_WARN, "SEC: FV decompressed (%r)\n", Status));
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Decompress FV! Status = %r\n", Status));
    return;
  }

  // DIAG BAR 3 (CYAN, y=120..159): FV decompressed, jumping to DXE Core!
  DrawDiagBar (3, 0xFF00FFFF);

  // Load DXE Core
  DEBUG ((EFI_D_WARN, "SEC: loading DXE core\n"));
  Status = LoadDxeCoreFromFv (NULL, 0);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Load DXE Core! Status = %r\n", Status));
  }
}

VOID
SecEntry (VOID)
{
  // Clean and invalidate caches left dirty by ABL before disabling D-cache
  SecCleanInvalidateDataCacheAll ();

  // Disable Data Cache
  ArmDisableDataCache ();

  // Invalidate Instruction Cache
  ArmInvalidateInstructionCache ();

  // Enable Instruction Cache
  ArmEnableInstructionCache ();

  // WriteBack+Invalidate (NOT plain Invalidate!) so live stack & gSecEntryArg0 are preserved
  WriteBackInvalidateDataCacheRange ((VOID *)FixedPcdGet64 (PcdCPUCoresStackBase), FixedPcdGet32 (PcdCPUCorePrimaryStackSize));
  WriteBackInvalidateDataCacheRange ((VOID *)FixedPcdGet64 (PcdFdBaseAddress),     FixedPcdGet32 (PcdFdSize));

  // Verify Exception Vector Table
  ASSERT (((UINTN)SecVectorTable & ARM_VECTOR_TABLE_ALIGNMENT) == 0);

  // Enable new Exception Vector Table
  ArmWriteVBar ((UINTN)SecVectorTable);

  // Enter Main SEC Function
  SecMain ();
}
