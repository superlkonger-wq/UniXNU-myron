##
#  Redmi K90 Pro Max (myron, SM8850 Canoe) Mu-Silicium Platform DSC — UniXNU Phase 1 v2
#  Pure open-source DXE stack (zero vendor binary DXEs), KaanapaliPkg SM8850 base,
#  SimpleFbDxe + FrameBufferSerialPortLib DEBUG console + UniXNU + DarwinBoot.
##

[Defines]
  PLATFORM_NAME                  = myron
  PLATFORM_GUID                  = F1824B05-9E44-4A1E-B788-5E42E4C89131
  PLATFORM_VERSION               = 0.2
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/myronPkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = RELEASE|DEBUG
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = myronPkg/myron.fdf
  USE_CUSTOM_DISPLAY_DRIVER      = 0

  # 0 = SM8850-AC (8 cores: 6 performance + 2 prime, 2 clusters)
  SOC_TYPE                       = 0

!include KaanapaliPkg/KaanapaliPkg.dsc.inc

[PcdsFixedAtBuild]
  # DDR Memory
  gArmTokenSpaceGuid.PcdSystemMemoryBase|0x80000000

  # UEFI Stack (carved inside verified 0xA6980000..0xC3DD0000 System RAM run)
  gArmPlatformTokenSpaceGuid.PcdCPUCoresStackBase|0xA760D000
  gArmPlatformTokenSpaceGuid.PcdCPUCorePrimaryStackSize|0x40000

  # SMBIOS
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemManufacturer|"Xiaomi"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemModel|"Redmi K90 Pro Max"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailModel|"myron"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemRetailSku|"25102RKBEC"
  gSiliciumPkgTokenSpaceGuid.PcdSmbiosSystemBoardModel|"myron"

  # Simple Frame Buffer (verified from live Redmi K90 Pro Max panel: 1200x2608 @ 32bpp, 0xFC800000)
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferWidth|1200
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferHeight|2608
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferColorDepth|32
  gSiliciumPkgTokenSpaceGuid.PcdFrameBufferDelay|0

  # Platform PEI
  gQcomPkgTokenSpaceGuid.PcdPlatformType|"LA"

[LibraryClasses]
  # Memory & Platform Libraries (pure OSS — no vendor Qualcomm DXE protocols)
  MemoryMapLib|myronPkg/Library/MemoryMapLib/MemoryMapLib.inf
  ConfigurationMapLib|myronPkg/Library/ConfigurationMapLib/ConfigurationMapLib.inf
  PlatformPeiLib|SiliciumNullPkg/Library/PlatformPeiLibNull/PlatformPeiLibNull.inf
  DeviceBootManagerLib|SiliciumNullPkg/Library/PlatformBootManagerLibNull/PlatformBootManagerLibNull.inf
  SmBiosTableLib|SiliciumNullPkg/Library/SmBiosTableLibNull/SmBiosTableLibNull.inf
  RamManagerLib|SiliciumNullPkg/Library/RamManagerLibNull/RamManagerLibNull.inf
  ErrataPatchesLib|SiliciumNullPkg/Library/ErrataPatchesLibNull/ErrataPatchesLibNull.inf

  # Override incompatible ColorBarDisplayDeviceStateLib on mu_basecore
  DisplayDeviceStateLib|MsGraphicsPkg/Library/DisplayDeviceStateLibNull/DisplayDeviceStateLibNull.inf

  # UniXNU firmware integration & FDT parsing (used in SEC MemoryMapLib and DXE UniXNURamDiskDxe)
  FdtLib|MdePkg/Library/BaseFdtLib/BaseFdtLib.inf
  UniXNULib|UniXNUPkg/Library/UniXNULib/UniXNULib.inf

[LibraryClasses.common.DXE_DRIVER, LibraryClasses.common.UEFI_APPLICATION, LibraryClasses.common.UEFI_DRIVER]
  HobLib|MdePkg/Library/DxeHobLib/DxeHobLib.inf

[Components]
  # UniXNU boot manager, Boot#### registrar, FAT initrd ramdisk driver, and XNU loader
  UniXNUPkg/Application/UniXNU/UniXNU.inf
  UniXNUPkg/Driver/UniXNUDxe/UniXNUDxe.inf
  UniXNUPkg/Driver/UniXNURamDiskDxe/UniXNURamDiskDxe.inf
  DarwinBootPkg/Driver/DarwinBoot.inf
