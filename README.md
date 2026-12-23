# UniXNU-myron (iOS/iPadOS 27 — Redmi K90 Pro Max)

面向 **Redmi K90 Pro Max（`myron`，高通 SM8850 / Canoe）** 的 **UniXNU schema v2** 设备仓库，目标系统为 **`ipados-27.0.1-24A446`（`arm64e` / XNU 12377.121.6）**，采用**公开仓库 GitHub Actions 云端编译（`macos-26` runner）+ 本机轻量工具真机刷测**的混合工作流。

## 仓库结构

* `board.toml`：schema v2 设备配置（默认 16 KiB CPU + 4 KiB GPU 混合页表，提供 `4k` 回退 defconfig）
* `feeds.toml`：固定 `KMUIPRO/UniXNU-sm8850-common`（提供 `sm8850.dtsi` 等 SoC 定义）
* `dts/myron.dts`：集成 `sm8850.dtsi` 与 `myron` 全部保留内存段（默认 16 GB RAM，若真机为 12 GB 需按注释改为 `0x240000000`）
* `configs/`：`myron_ipados27_defconfig`（16K）与 `myron_ipados27_4k_defconfig`（4K 回退）
* `patches/xnu-12377/`：`platform-power.patch`（配合主线已内置的 `arm64-aff2-mpidr-and-16cpus.patch`，无 `start.s` 冲突）
* `uefi-overlay/`：集成 `UniXNU.inf`、`UniXNUDxe.inf`、`UniXNURamDiskDxe.inf`、`DarwinBoot.inf` 与 `SimpleFbDxe` 的 `myronPkg` 覆盖包
* `.github/workflows/package.yml`：一键在 GitHub Actions `macos-26` 上拉取 `UniXNU` + `Mu-Silicium`，叠加 `uefi-overlay/` 并构建 `boot.img`

## 使用流程

1. **真机只读体检（首次必做）**：在工作区根目录执行 `./collect-myron-info.sh`，确认本机 PAC（`paca`/`pacg`）、RAM 容量（12 GB 还是 16 GB）与实时保留内存表。
2. **推送到 GitHub 公开仓库并触发 CI**：在仓库页面进入 **Actions → package → Run workflow**，选择 `os = 27`、`page_size = 16k`（若 EL2 限制 16K 可切换 `4k`）。
3. **仅内存临时测试启动（不伤 Android 数据）**：下载构建产物 `images-myron-27-16k` 中的 `boot.img`，手机进 Fastboot 后执行：

```sh
fastboot boot boot.img
```

> **数据安全声明**：当前阶段只做 `fastboot boot` 纯内存启动，**严禁**执行 `fastboot flash` 或在未切分独立 `unixnu` 分区前写入 `userdata`。
