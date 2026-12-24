#!/usr/bin/env python3
"""Validate the myron Mu-Silicium memory map before building UEFI.

The map mixes live-FDT reserved ranges with allocations owned by UEFI/XNU.
Every entry MUST be 4 KiB page-aligned (ArmMmuLibCore rejects unaligned ranges
with EFI_INVALID_PARAMETER) and non-overlapping.
"""

from __future__ import annotations

import re
from pathlib import Path


ROOT = Path(__file__).resolve().parent
MAP = ROOT / "Platforms/Xiaomi/myronPkg/Library/MemoryMapLib/MemoryMapLib.c"
ENTRY = re.compile(
    r'\{"(?P<name>[^"]+)",\s*'
    r'(?P<base>0x[0-9A-Fa-f]+),\s*'
    r'(?P<size>0x[0-9A-Fa-f]+),\s*'
    r'(?P<hob>\w+),\s*(?P<resource>\w+),'
)


def fail(message: str) -> None:
    raise SystemExit(f"memory-map: {message}")


text = MAP.read_text(encoding="utf-8")
entries = []
for match in ENTRY.finditer(text):
    item = match.groupdict()
    item["name"] = item["name"].strip()
    item["base"] = int(item["base"], 16)
    item["size"] = int(item["size"], 16)
    if (item["base"] & 0xFFF) != 0 or (item["size"] & 0xFFF) != 0 or item["size"] == 0:
        fail(f'{item["name"]} ({item["base"]:#x}+{item["size"]:#x}) is not 4 KiB page-aligned')
    entries.append(item)

if len(entries) < 70 or len(entries) >= 120:
    fail(f"parsed {len(entries)} descriptors; expected 70..119 (MAX_ARM_MEMORY_REGION_DESCRIPTOR_COUNT=128)")

by_name = {entry["name"]: entry for entry in entries}
required = {
    "GUNYAH_HYP_REGION": (0x80000000, 0x00E00000),
    "Display_Reserved": (0xFC800000, 0x02B00000),
    "DUMP_DISPLAY_REGION": (0xFF3FF000, 0x00001000),
    "RAMOOPS_REGION": (0xFF400000, 0x00200000),
    "HYPERVISOR_EXTENDED_": (0xC3DD0000, 0x00A30000),
    "TRUST_UI_VM_REGION": (0xF3800000, 0x05000000),
    "OEM_VM_REGION": (0xF8800000, 0x03800000),
    "UEFI_FD": (0xA7100000, 0x00300000),
    "Kernel": (0xA8000000, 0x10000000),
    "DXE_Heap": (0xB8000000, 0x0BDD0000),
    "High_DRAM": (0x8C0000000, 0x300000000),
}
for name, expected in required.items():
    entry = by_name.get(name)
    if entry is None:
        fail(f"missing {name}")
    actual = entry["base"], entry["size"]
    if actual != expected:
        fail(f"{name} is {actual[0]:#x}+{actual[1]:#x}, expected {expected[0]:#x}+{expected[1]:#x}")

if by_name["DXE_Heap"]["base"] + by_name["DXE_Heap"]["size"] != by_name["HYPERVISOR_EXTENDED_"]["base"]:
    fail("DXE heap no longer ends at the hypervisor-extended reservation boundary")

memory = sorted(
    (entry for entry in entries if entry["hob"] == "AddMem"),
    key=lambda entry: (entry["base"], entry["size"], entry["name"]),
)
for left, right in zip(memory, memory[1:]):
    left_end = left["base"] + left["size"]
    if left_end > right["base"]:
        fail(
            f'{left["name"]} {left["base"]:#x}..{left_end:#x} overlaps '
            f'{right["name"]} {right["base"]:#x}..{right["base"] + right["size"]:#x}'
        )

print(f"PASS: {len(entries)} descriptors, {len(memory)} AddMem ranges, ALL 4K-aligned, 0 overlaps")
