# AGENTS.md — UniXNU-myron (Redmi K90 Pro Max, SM8850, iOS/iPadOS 27)

- Target device: **Redmi K90 Pro Max (`myron`, Qualcomm SM8850 / Canoe)**
- Target OS profile: **`ipados-27.0.1-24A446` (`arm64e`, XNU 12377.121.6)**
- Schema version: **2** (shared `sm8850` SoC feed + embedded `uefi-overlay/` for single-repo GitHub Actions cloud builds)
- Safety rule: Phase 1 is **RAM-only (`fastboot boot`)** — never write to UFS / `userdata` until a live GPT storage audit confirms a dedicated `unixnu` partition.
- Reference docs: https://unixnu.com/zh/porting/steps , https://unixnu.com/zh/porting/arm64e
