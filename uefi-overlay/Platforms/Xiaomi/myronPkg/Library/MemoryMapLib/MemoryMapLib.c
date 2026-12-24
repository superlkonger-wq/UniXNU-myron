#include <Library/MemoryMapLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/FdtLib.h>

// Static memory map for Redmi K90 Pro Max (myron, SM8850 Canoe, 16 GB RAM).
// Every single Address and Length MUST be 4 KiB page-aligned (ArmMmuLibCore rejects
// unaligned entries like 0xFF3FF800 + 0x800 with EFI_INVALID_PARAMETER!).
STATIC
EFI_MEMORY_REGION_DESCRIPTOR
gMemoryDescriptor[] = {
  // Name, Address, Length, HobOption, ResourceType, ResourceAttribute, MemoryType, ArmAttribute

  // Stock reserved-memory nodes from the live myron FDT.
  {"GUNYAH_HYP_REGION   ", 0x80000000, 0x00E00000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"RESERVED_REGION     ", 0x80E00000, 0x00400000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"CPUCP_PDP_REGION    ", 0x81200000, 0x00200000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"XBL_DTLOG_REGION    ", 0x81A00000, 0x00060000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"AOP_IMAGE_REGION    ", 0x81C00000, 0x00060000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"AOP_CMD_DB_REGION   ", 0x81C60000, 0x00020000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"AOP_TME_UEFI_MERGED_", 0x81C80000, 0x00074000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"SMEM_REGION         ", 0x81D00000, 0x00200000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"PDP_NS_SHARED_REGION", 0x81F00000, 0x00100000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"CPUCP_SCANDUMP_REGIO", 0x82000000, 0x00380000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"ADSP_MHI_REGION     ", 0x82380000, 0x00020000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"SOCCP_SDI_REGION    ", 0x823A0000, 0x00040000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"PMIC_MINII_DUMP_REGI", 0x823E0000, 0x00080000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"QUP_FW_REGION       ", 0x82460000, 0x00018000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"PVM_FW_REGION       ", 0x824A0000, 0x00100000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"TZ_STAT_REGION      ", 0x82700000, 0x00100000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"QDSS_APPS_REGION    ", 0x82800000, 0x02000000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"DSM_PARTITION_1_REGI", 0x84A00000, 0x05500000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"DSM_PARTITION_2_REGI", 0x89F00000, 0x00A80000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"MPSS_REGION         ", 0x8AA00000, 0x0EB00000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"Q6_MPSS_DTB_REGION  ", 0x99500000, 0x00080000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"IPA_FW_REGION       ", 0x99580000, 0x00010000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"IPA_GSI_REGION      ", 0x99590000, 0x0000A000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"GPU_MICROCODE_REGION", 0x9959A000, 0x00002000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"CAMERA_REGION       ", 0x99600000, 0x00800000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"CAMERA_2_REGION     ", 0x99E00000, 0x00800000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"VIDEO_REGION        ", 0x9A600000, 0x00800000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"CVP_REGION          ", 0x9AE00000, 0x00700000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"CDSP_REGION         ", 0x9B500000, 0x01900000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"Q6_CDSP_DTB_REGION  ", 0x9CE00000, 0x00080000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"DCP_DTB_REGION      ", 0xA0050000, 0x00080000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"DCP_REGION          ", 0xA00D0000, 0x00300000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"SOCCP_REGION        ", 0xA03D0000, 0x00500000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"SOCCP_DTB_REGION    ", 0xA08D0000, 0x00040000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"Q6_ADSP_DTB_REGION  ", 0xA1380000, 0x00080000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"ADSPSLPI_REGION     ", 0xA1400000, 0x05580000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"HYPERVISOR_EXTENDED_", 0xC3DD0000, 0x00A30000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"XBL_RAMDUMP_REGION  ", 0xD7800000, 0x00200000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"GLOBAL_SYNC_REGION  ", 0xD7A00000, 0x00200000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"TZ_MERGED_REGION    ", 0xD8000000, 0x00800000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"TRUST_UI_VM_REGION  ", 0xF3800000, 0x05000000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"OEM_VM_REGION       ", 0xF8800000, 0x03800000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"SHM                 ", 0xFC200000, 0x00400000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"Display_Reserved",   0xFC800000, 0x02B00000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_THROUGH_XN},
  // Rounded outward to 4 KiB page boundary (live FDT is 0xFF3FF800 + 0x800; ArmMmuLib requires 4K align).
  {"DUMP_DISPLAY_REGION ", 0xFF3FF000, 0x00001000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"RAMOOPS_REGION      ", 0xFF400000, 0x00200000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"LLCC_LPI_REGION     ", 0xFF800000, 0x00800000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  {"LCP_DARE_REGION     ", 0x880000000, 0x06000000, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},

  // UEFI allocations carved from the verified System RAM run 0xA6980000..0xC3DD0000.
  {"FD_Reserved",        0xA7000000, 0x00100000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK},
  {"UEFI_FD",            0xA7100000, 0x00300000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK},
  {"UEFI_FD_Reserved",   0xA7400000, 0x00200000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK},
  {"Info_Blk",           0xA7601000, 0x00001000, AddMem, SYS_MEM, SYS_MEM_CAP, RtData, WRITE_BACK_XN},
  {"MMU_PageTables",     0xA7602000, 0x00003000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK_XN},
  {"Log_Buffer",         0xA7605000, 0x00008000, AddMem, SYS_MEM, SYS_MEM_CAP, RtData, WRITE_BACK_XN},
  {"UEFI_Stack",         0xA760D000, 0x00040000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK_XN},
  {"SEC_Heap",           0xA764D000, 0x0008C000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK_XN},
  {"Sched_Heap",         0xA76D9000, 0x00400000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK_XN},
  {"FV_Region",          0xA7AD9000, 0x00400000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK_XN},
  {"UEFI_RESV",          0xA7ED9000, 0x00127000, AddMem, SYS_MEM, SYS_MEM_CAP, BsData, WRITE_BACK_XN},
  {"Kernel",             0xA8000000, 0x10000000, AddMem, SYS_MEM, SYS_MEM_CAP, Reserv, WRITE_BACK_XN},
  // 0xB8000000..0xC3DD0000 is the verified free gap below HYPERVISOR_EXTENDED_REGION.
  {"DXE_Heap",           0xB8000000, 0x0BDD0000, AddMem, SYS_MEM, SYS_MEM_CAP, Conv,   WRITE_BACK_XN},
  // Verified contiguous high-DRAM window on 16 GB myron (iomem.txt: 0x8C0000000..0xBE6418000 free);
  // replaced dynamically from live FDT /memory when MyronPrepareMemoryMap() succeeds.
  {"High_DRAM",          0x8C0000000, 0x300000000, AddMem, SYS_MEM, SYS_MEM_CAP, Conv, WRITE_BACK_XN},

  // Other Memory Regions
  {"IMEM_Base",          0x14680000, 0x0002A000, NoHob,  MMAP_IO, INITIALIZED, Conv, NS_DEVICE},
  {"IMEM_Cookie_Base",   0x146AA000, 0x00016000, AddDev, MMAP_IO, INITIALIZED, Conv, NS_DEVICE},

  // Register Regions
  {"IPC_ROUTER_TOP",     0x00400000, 0x00100000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"SECURITY_CONTROL",   0x00780000, 0x00007000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"QUP",                0x00800000, 0x00300000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"PRNG_CFG_PRNG",      0x010C0000, 0x0000C000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"CRYPTO0_CRYPTO",     0x01DC0000, 0x00040000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"CLK_TCSR_TCSR_REGS", 0x01F00000, 0x00100000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"PERIPH_SS",          0x08800000, 0x00100000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"USB",                0x0A600000, 0x00200000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"AOSS",               0x0B000000, 0x04000000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"TLMM",               0x0F000000, 0x01000000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"SMMU",               0x15000000, 0x00200000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
  {"APSS_HM",            0x17000000, 0x02000000, AddDev, MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE}
};

#define MYRON_RANGE_LIMIT    MAX_ARM_MEMORY_REGION_DESCRIPTOR_COUNT
#define MYRON_PAGE_MASK      0xFFFULL
#define MYRON_HIGH_DRAM_MIN  0x8C0000000ULL
#define MYRON_HIGH_DRAM_CAP  0xBE0000000ULL
#define MYRON_RD_MAILBOX     0xA70FF000ULL

typedef struct {
  UINT64  Base;
  UINT64  End;
} MYRON_RANGE;

STATIC EFI_MEMORY_REGION_DESCRIPTOR  mPrepared[MYRON_RANGE_LIMIT];
STATIC UINTN                         mPreparedCount = 0;

STATIC
BOOLEAN
RangeCut (
  IN OUT MYRON_RANGE  *Ranges,
  IN OUT UINTN        *Count,
  IN     MYRON_RANGE  Cut
  )
{
  MYRON_RANGE  Out[MYRON_RANGE_LIMIT];
  UINTN        Used = 0;

  if (Cut.End <= Cut.Base) {
    return TRUE;
  }

  for (UINTN i = 0; i < *Count; i++) {
    MYRON_RANGE  R = Ranges[i];
    if (R.End <= Cut.Base || R.Base >= Cut.End) {
      if (Used >= MYRON_RANGE_LIMIT) {
        return FALSE;
      }
      Out[Used++] = R;
    } else {
      if (R.Base < Cut.Base) {
        if (Used >= MYRON_RANGE_LIMIT) {
          return FALSE;
        }
        Out[Used++] = (MYRON_RANGE){ R.Base, Cut.Base };
      }
      if (R.End > Cut.End) {
        if (Used >= MYRON_RANGE_LIMIT) {
          return FALSE;
        }
        Out[Used++] = (MYRON_RANGE){ Cut.End, R.End };
      }
    }
  }

  CopyMem (Ranges, Out, Used * sizeof (MYRON_RANGE));
  *Count = Used;
  return TRUE;
}

STATIC
BOOLEAN
AppendDesc (
  IN     EFI_MEMORY_REGION_DESCRIPTOR  Desc,
  IN     UINT64                        Base,
  IN     UINT64                        End,
  IN OUT UINTN                         *Count
  )
{
  if (End <= Base || ((Base | End) & MYRON_PAGE_MASK) != 0) {
    return FALSE;
  }

  if (*Count >= MYRON_RANGE_LIMIT - 1) {
    return FALSE;
  }

  Desc.Address = Base;
  Desc.Length  = End - Base;
  mPrepared[(*Count)++] = Desc;
  return TRUE;
}

STATIC
BOOLEAN
GetLiveInitrd (
  IN  CONST VOID   *Fdt,
  OUT MYRON_RANGE  *Range
  )
{
  CONST UINT64  *Mailbox = (CONST UINT64 *)(UINTN)MYRON_RD_MAILBOX;

  if (Mailbox[0] == 0x314B44524E584E55ULL && Mailbox[1] != 0 &&
      Mailbox[2] >= 24 && Mailbox[2] <= (256ULL * 1024 * 1024) &&
      Mailbox[1] <= MAX_UINT64 - Mailbox[2] &&
      *(CONST UINT64 *)(UINTN)Mailbox[1] == 0x315441464E584E55ULL)
  {
    Range->Base = Mailbox[1];
    Range->End  = Mailbox[1] + Mailbox[2];
    return Range->Base < Range->End;
  }

  INT32  Chosen = FdtPathOffset (Fdt, "/chosen");
  if (Chosen >= 0) {
    INT32       StartLen = 0, EndLen = 0;
    CONST VOID  *Start   = FdtGetProp (Fdt, Chosen, "linux,initrd-start", &StartLen);
    CONST VOID  *End     = FdtGetProp (Fdt, Chosen, "linux,initrd-end", &EndLen);
    if (Start != NULL && End != NULL &&
        (StartLen == 4 || StartLen == 8) && (EndLen == 4 || EndLen == 8))
    {
      Range->Base = (StartLen == 4) ? Fdt32ToCpu (ReadUnaligned32 (Start)) : Fdt64ToCpu (ReadUnaligned64 (Start));
      Range->End  = (EndLen == 4)   ? Fdt32ToCpu (ReadUnaligned32 (End))   : Fdt64ToCpu (ReadUnaligned64 (End));
      return Range->Base < Range->End && Range->End <= MAX_UINT64 - MYRON_PAGE_MASK;
    }
  }

  return FALSE;
}

VOID
MyronPrepareMemoryMap (
  IN CONST VOID  *Fdt
  )
{
  UINTN        Count = 0;
  MYRON_RANGE  Inputs[2];
  UINTN        InputCount = 0;

  mPreparedCount = 0;

  if (Fdt == NULL || ((UINTN)Fdt & 3) != 0 || FdtCheckHeader (Fdt) != 0) {
    return;
  }

  UINT32  FdtTotal = FdtTotalSize (Fdt);
  if (FdtTotal < 40 || FdtTotal > SIZE_4MB) {
    return;
  }

  // Record live ABL FDT range (4K-aligned outward) so MMU maps it for DXE/UniXNURamDiskDxe/DarwinBoot
  Inputs[InputCount].Base = ((UINT64)(UINTN)Fdt) & ~MYRON_PAGE_MASK;
  Inputs[InputCount].End  = (((UINT64)(UINTN)Fdt) + FdtTotal + MYRON_PAGE_MASK) & ~MYRON_PAGE_MASK;
  InputCount++;

  // Record live ABL initrd range (4K-aligned outward)
  MYRON_RANGE  Initrd;
  if (GetLiveInitrd (Fdt, &Initrd)) {
    Inputs[InputCount].Base = Initrd.Base & ~MYRON_PAGE_MASK;
    Inputs[InputCount].End  = (Initrd.End + MYRON_PAGE_MASK) & ~MYRON_PAGE_MASK;
    InputCount++;
  }

  // Copy all static descriptors except the static High_DRAM fallback (recomputed from live /memory below)
  BOOLEAN  HaveDynamicHigh = FALSE;
  MYRON_RANGE  HighFree[MYRON_RANGE_LIMIT];
  UINTN        HighCount = 0;

  INT32  Memory = FdtPathOffset (Fdt, "/memory");
  if (Memory >= 0) {
    INT32        RegLen = 0;
    CONST UINT8  *Reg   = FdtGetProp (Fdt, Memory, "reg", &RegLen);
    if (Reg != NULL && RegLen > 0 && (RegLen % 16) == 0) {
      for (INT32 Off = 0; Off < RegLen && HighCount < MYRON_RANGE_LIMIT; Off += 16) {
        UINT64  Base = Fdt64ToCpu (ReadUnaligned64 (Reg + Off));
        UINT64  Size = Fdt64ToCpu (ReadUnaligned64 (Reg + Off + 8));
        if (Size == 0 || Size > MAX_UINT64 - Base) {
          continue;
        }
        UINT64  End = Base + Size;
        if (End <= MYRON_HIGH_DRAM_MIN || Base >= MYRON_HIGH_DRAM_CAP) {
          continue;
        }
        if (Base < MYRON_HIGH_DRAM_MIN) {
          Base = MYRON_HIGH_DRAM_MIN;
        }
        if (End > MYRON_HIGH_DRAM_CAP) {
          End = MYRON_HIGH_DRAM_CAP;
        }
        HighFree[HighCount++] = (MYRON_RANGE){ Base, End };
      }

      // Subtract /reserved-memory subnodes and FDT memreserve entries from HighFree
      INT32  Res = FdtPathOffset (Fdt, "/reserved-memory");
      if (Res >= 0) {
        for (INT32 Node = FdtFirstSubnode (Fdt, Res); Node >= 0; Node = FdtNextSubnode (Fdt, Node)) {
          INT32        RLen = 0;
          CONST UINT8  *RReg = FdtGetProp (Fdt, Node, "reg", &RLen);
          if (RReg == NULL || RLen <= 0 || (RLen % 16) != 0) {
            continue;
          }
          for (INT32 Off = 0; Off < RLen; Off += 16) {
            UINT64  RBase = Fdt64ToCpu (ReadUnaligned64 (RReg + Off));
            UINT64  RSize = Fdt64ToCpu (ReadUnaligned64 (RReg + Off + 8));
            if (RSize != 0 && RSize <= MAX_UINT64 - RBase) {
              RangeCut (HighFree, &HighCount, (MYRON_RANGE){ RBase & ~MYRON_PAGE_MASK, (RBase + RSize + MYRON_PAGE_MASK) & ~MYRON_PAGE_MASK });
            }
          }
        }
      }

      // Sort and coalesce HighFree ranges (e.g. 0x8C0000000..0xA00000000 + 0xA00000000..0xBE0000000 -> 12.5 GiB contiguous!)
      for (UINTN i = 0; i < HighCount; i++) {
        for (UINTN j = i + 1; j < HighCount; j++) {
          if (HighFree[j].Base < HighFree[i].Base) {
            MYRON_RANGE  Tmp = HighFree[i];
            HighFree[i] = HighFree[j];
            HighFree[j] = Tmp;
          }
        }
      }
      UINTN  Merged = 0;
      for (UINTN i = 0; i < HighCount; i++) {
        if (Merged > 0 && HighFree[Merged - 1].End >= HighFree[i].Base) {
          if (HighFree[i].End > HighFree[Merged - 1].End) {
            HighFree[Merged - 1].End = HighFree[i].End;
          }
        } else {
          HighFree[Merged++] = HighFree[i];
        }
      }
      HighCount = Merged;

      // Verify at least 1 GiB of high DRAM before overriding static fallback
      UINT64  TotalHigh = 0;
      for (UINTN i = 0; i < HighCount; i++) {
        UINT64  B = ALIGN_VALUE (HighFree[i].Base, SIZE_2MB);
        UINT64  E = HighFree[i].End & ~((UINT64)SIZE_2MB - 1);
        if (E > B) {
          TotalHigh += (E - B);
        }
      }
      if (TotalHigh >= SIZE_1GB) {
        HaveDynamicHigh = TRUE;
      }
    }
  }

  // 1. Copy static descriptors
  for (UINTN i = 0; i < ARRAY_SIZE (gMemoryDescriptor); i++) {
    if (HaveDynamicHigh && AsciiStrCmp (gMemoryDescriptor[i].Name, "High_DRAM") == 0) {
      continue;
    }
    if (Count >= MYRON_RANGE_LIMIT - 1) {
      return;
    }
    mPrepared[Count++] = gMemoryDescriptor[i];
  }

  // 2. Append any uncovered pieces of ABL_FDT and ABL_Initrd so the MMU maps them cleanly
  for (UINTN i = 0; i < InputCount; i++) {
    MYRON_RANGE  Missing[MYRON_RANGE_LIMIT] = { Inputs[i] };
    UINTN        MissingCount               = 1;
    for (UINTN j = 0; j < Count; j++) {
      if (!RangeCut (Missing, &MissingCount, (MYRON_RANGE){ mPrepared[j].Address, mPrepared[j].Address + mPrepared[j].Length })) {
        return;
      }
    }
    EFI_MEMORY_REGION_DESCRIPTOR  InputDesc = {
      "ABL_Input", 0, 0, AddMem, MEM_RES, SYS_MEM_CAP, Reserv, WRITE_BACK_XN
    };
    for (UINTN j = 0; j < MissingCount; j++) {
      if (!AppendDesc (InputDesc, Missing[j].Base, Missing[j].End, &Count)) {
        return;
      }
    }
  }

  // 3. Append dynamic High_DRAM ranges (cut against Inputs & static entries first)
  if (HaveDynamicHigh) {
    for (UINTN j = 0; j < Count; j++) {
      if (!RangeCut (HighFree, &HighCount, (MYRON_RANGE){ mPrepared[j].Address, mPrepared[j].Address + mPrepared[j].Length })) {
        return;
      }
    }
    EFI_MEMORY_REGION_DESCRIPTOR  HighDesc = {
      "High_DRAM", 0, 0, AddMem, SYS_MEM, SYS_MEM_CAP, Conv, WRITE_BACK_XN
    };
    for (UINTN i = 0; i < HighCount; i++) {
      UINT64  B = ALIGN_VALUE (HighFree[i].Base, SIZE_2MB);
      UINT64  E = HighFree[i].End & ~((UINT64)SIZE_2MB - 1);
      if (E > B && !AppendDesc (HighDesc, B, E, &Count)) {
        return;
      }
    }
  }

  mPreparedCount = Count;
}

VOID
GetMemoryMap (
  OUT EFI_MEMORY_REGION_DESCRIPTOR **MemoryDescriptor,
  OUT UINT8                         *MemoryDescriptorCount)
{
  *MemoryDescriptor      = (mPreparedCount != 0) ? mPrepared : gMemoryDescriptor;
  *MemoryDescriptorCount = (mPreparedCount != 0) ? (UINT8)mPreparedCount : ARRAY_SIZE (gMemoryDescriptor);
}
