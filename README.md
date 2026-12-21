# NVIDIA P102-100 Linux Gen 2 ×4 — Colten Steele Studios

## Our first recorded stable and usable Gen 2 in Linux for the P102-100

**On 10 December 2026, Project Dino achieved a physical PCIe Gen 2 ×4 connection on the NVIDIA P102-100 under Linux and completed 187 successful CUDA computation and transfer runs.** The GPU and its upstream port were observed at **5.0 GT/s ×4 in all 563 recorded checks at each end**, including 187 checks with a CUDA child active. Measured host–GPU transfer bandwidth increased from roughly 0.8 GB/s to **1.55–1.67 GB/s**.

This is the lead milestone in our mining-GPU research: a working **P102-100 / GP102 Linux Gen 2 connection demonstrated through correct computation and repeated transfers**, supported by dated measurements, source identities and the observed initialization sequence.

**[Read the Linux P102 Gen 2 result](linux/p102-gen2/README.md)** · **[Replication and verification guide](linux/p102-gen2/REPLICATION.md)** · **[How the initialization sequence worked](linux/p102-gen2/OBSERVED-SEQUENCE.md)**

### The recorded proof

| Check | Result |
|---|---:|
| GPU and direct upstream PCIe link | **5.0 GT/s ×4 at both ends** |
| Native SM61 / cuBLAS computation programs | **94 / 94 passed** |
| Pinned-transfer programs | **93 / 93 passed** |
| Total successful CUDA programs | **187** |
| Gen 2 link observations | **563 / 563 at each end** |
| Repeated validation duration | **120.044688 seconds** |
| Peak measured GPU temperature | **38°C** |

### Approximately double the measured PCIe bandwidth

| 32 MiB pinned transfers | Same-session Gen 1 | Verified Gen 2 | Increase |
|---|---:|---:|---:|
| Host → GPU | 0.8047 GB/s | **1.5508 GB/s** | **92.7%** |
| GPU → host | 0.8354 GB/s | **1.6740 GB/s** | **100.4%** |

These are decimal GB/s. The Gen 2 values are medians of 93 per-run medians, with five repetitions per size and direction. Numerical computation and transfer-integrity checks passed. The [original dated report](docs/dino-p102-linux-gen2-20261210.md), [benchmark CSV](data/dino-p102-linux-gen2-20261210.csv) and [sanitized analysis JSON](linux/p102-gen2/data/cuda-validation-20261210.json) preserve the measurement definitions.

### What made the Linux result work

Early initialization briefly negotiated Gen 2 before normal driver initialization returned the connection to Gen 1. The decisive inspection found seven of eight intended register fields intact. A guarded correction of the remaining speed-control field, followed by one upstream retrain, produced the accepted Gen 2 link and the successful CUDA validation.

The new Linux area includes the **exact final correction source**, its SHA-256, an explanation of the successful sequence, a **read-only physical-link observer**, and instructions for reproducing the measurement conditions. Tested platform: ASUS B250 Mining Expert, Core i5-7500, P102-100 `10de:1b07`, Ubuntu 24.04.5 LTS, kernel `7.0.0-31-generic`, NVIDIA `580.196.07` and CUDA 12.9.

“Our first recorded stable and usable” describes this project's dated CUDA result. The guide distinguishes its demonstrated same-boot state from a complete clean-boot installer and repeated reboot qualification. PCIe bandwidth is measured separately from FPS and AI token rate.

## New Windows result — Queen: 27B Smart AI at 51 tokens/s

**21 December 2026:** Our Windows P102-100 (10 GB) ran the PrismML Bonsai 2.5 27B MTP profile with a 32K configured context. Three matched high-reasoning requests passed on both profiles. Weighted generation rose from **19.32 to 51.09 tokens/s (2.64×)**; total request time fell from **62.682 to 27.059 seconds**. A separate 17-token coding test with reasoning off reached **61.57 tokens/s**.

Could this be a world-first documented Windows P102-100 result at this speed? Worldwide priority remains unverified. Gen 2 ×4 was confirmed at hardware admission, while loaded NVIDIA-SMI samples showed Gen 1 ×4; continuous physical Gen 2 during these speed tests is not established. The benchmark is verified; permanent MTP deployment, reboot and full game/AI integration acceptance remain pending.

**[Read the Windows MTP benchmark and replication parameters](docs/queen-windows-mtp-20261221.md)** · [Sanitized measurements](data/queen-windows-mtp-20261221.csv) · [Studio research site](https://headless-fzilvlsgnve-timmywaddell1-140d.wix-site-host.com/)

## Explore the results

| Area | What is documented | Start here |
|---|---|---|
| **P102-100 Gen 2 on Linux — lead result** | Paired physical Gen 2 ×4, 187 CUDA passes, approximately doubled transfer bandwidth, initialization research | [Linux Gen 2](linux/p102-gen2/README.md) |
| Dino Bonsai 2.5 optimization | Native MTP: **21.38 → 64.25 tokens/s** on the matched counting request; later **64.44 tokens/s** repetition | [Exact profile and benchmark](linux/bonsai-2.5-mtp/README.md) |
| Queen Mobile Legends on Windows | **1080p**, P102 rendering, Gen 2 ×4, BlueStacks Pie64 settings and AI/game resource sharing | [Setup and results](docs/queen-mobile-legends-p102-1080p-20261212.md) |
| Queen Windows GTA V and Godot | Dual-GPU rendering, owner-observed 70–75 FPS GTA V at 1080p, original city functionality | [Windows P102 report](cards/p102-100.md) |
| **Queen Windows MTP — 21 December** | **19.32 → 51.09 t/s Smart**, 61.57 t/s short coding peak; 32K, matched correctness checks | [Windows MTP evidence](docs/queen-windows-mtp-20261221.md) |
| Queen Windows local AI | Full Bonsai 2.5 27B, 32K configured context, GPU speech and physical-link observations | [Windows AI recipe](docs/queen-windows-ai.md) |
| P104-100 Linux | Gen 2 ×4 transfer measurements and manual reactivation after reboot | [P104 research](cards/p104-100.md) |
| CMP 70HX Linux | Reproduced unlocked selector state, BF16/FP16 tensor computation and local inference | [CMP 70HX research](cards/cmp-70hx.md) |

## Supporting result: Dino reaches approximately 65 tokens/s with Bonsai 2.5

On the working Linux P102 platform, the official **Ternary Bonsai 2.5 27B MTP model** and PrismML runtime delivered **64.250420 decode tokens/s**, compared with **21.378565 tokens/s** with MTP disabled: **3.01×** on the recorded 160-output-token counting request. A later clock-instrumented repetition reached **64.435183 tokens/s**.

The successful profile used a **4,096-token context**, reasoning off, one parallel slot, full GPU offload, native `draft-mtp`, maximum draft length **3**, and minimum draft probability **0.1**. The counting request accepted **118 / 120** draft tokens. The publication includes the exact official runtime/model, download links, checksums, launch arguments, request bodies and the original task results.

Both sides of the MTP comparison already used Gen 2 ×4. This measures the **MTP optimization on Dino**; it is not a Gen 1 versus Gen 2 AI speed comparison. The guide also records the separate memory-clock observations that explain why the same profile can run more slowly.

**[Read the Dino Bonsai 2.5 optimization and reproduction guide](linux/bonsai-2.5-mtp/README.md)** · [Benchmark data](linux/bonsai-2.5-mtp/bonsai-benchmark-data.json)

## Windows update: Mobile Legends at 1080p on Queen

**Recorded 12 December 2026, Thailand:** Mobile Legends: Bang Bang is running online through **BlueStacks 5 Pie64**, with the **P102-100 rendering**, the GT 1030 driving the display, and physical Gen 2 ×4 confirmed at both PCIe ends.

The recorded configuration is **1920 × 1080**, four CPU cores, **12 GB allocated on a 24 GB host**, High Performance mode, Vulkan & OpenGL, and a 100 FPS cap. Menu spot readings were **90 FPS in the lobby** and **41 FPS in a skin-selection screen**; these are individual readings, not match averages. Queen's existing AI/game controller now recognizes the complete player lifetime and preserves the saved AI return state.

**[Open the Windows Mobile Legends setup, optimization and replication guide](docs/queen-mobile-legends-p102-1080p-20261212.md)** · [Public settings and measurement record](data/queen-mobile-legends-20261212.json)

## Earlier results remain available

| Recorded result | Evidence |
|---|---|
| Queen Windows AI, 28 November | **18.94 tokens/s**, 32K configured context, CUDA Whisper on GT 1030; **3,049 / 3,049** physical Gen 2 observations across 2 h 36 min — [report](docs/queen-windows-ai.md) |
| Queen per-turn CUDA checks, 30 November report | **19.86 tokens/s** short decode sample and **11 successful integrity checks** — [report](docs/queen-turn-priming-20261130.md) |
| Queen Windows restart/sign-in, 27 November | Automatic Gen 2 restoration, five pinned transfer trials and zero arithmetic errors — [acceptance record](docs/reboot-status.md#verified-windows-reboot-recovery--27-november-2026) |
| P104 Linux reboot + manual reactivation | **1.544 GB/s H2D / 1.669 GB/s D2H**, physical Gen 2 ×4 — [data](data/p104-gen2-bandwidth.csv) |
| CMP 70HX tensor work | Intended selector values plus BF16/FP16 and Qwen3 computation; performance observations recorded separately from unlock causality — [report](cards/cmp-70hx.md) |

The November Queen results used the earlier **8 GB host-memory configuration**. The December Mobile Legends report records the upgraded **24 GB** configuration. Dino's historical P104 gaming results and the later P102 Linux work are also identified separately.

### Historical budget builds

These are approximate recorded expenditures as published on 27 November 2026, including reused components; they are not current retail prices or the cost of later upgrades.

| Workstation at that date | Mining GPU | GPU purchase | Recorded project expenditure |
|---|---|---:|---:|
| Dino | P104-100 8 GB | $24 | $185 |
| Harry | CMP 70HX 8 GB | $41 | $303 |
| Queen | P102-100 10 GB | $42 | $198 |

See the [Queen parts ledger](cards/p102-100.md#project-queen--budget-and-parts), [Harry build record](cards/cmp-70hx.md#recorded-build-expenditure), and card reports for what was included. Dino's later P102 migration is outside that historical P104 tally.

## Reproduce, compare and contribute

Start with the guide for the **specific card and operating system**. Record the actual hardware identity, driver/runtime versions, physical link, workload and numerical correctness. The [methodology](docs/methodology.md), [restart evidence matrix](docs/reboot-status.md) and [contribution guide](CONTRIBUTING.md) explain how to submit comparable, sanitized results. Upcoming work is listed in the [roadmap](ROADMAP.md).

[Submit an independent reproduction or correction](https://github.com/Timmywaddell/colten-steele-studios-mining-card-unlock/issues). Public source and data are linked beside their results; proprietary driver, model and game binaries remain with their respective publishers. The source's version and identity checks are part of the documented experiment.

## Attribution

The research builds on [KODAMA Technology's Windows P102 work](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER), [mai1346's P104 Linux work](https://github.com/mai1346/p104-gen2), earlier work by [WJNKAC](https://github.com/WJNKAC) and [skbskhud](https://github.com/skbskhud/p104-unlock-v3), and [UT8IFG's P104 Linux research](https://github.com/UT8IFG/p104-100-unlock-linux). [Zagitta/gpu-unlock](https://github.com/Zagitta/gpu-unlock) provides the CMP tensor method. [PrismML](https://github.com/PrismML-Eng/llama.cpp) supplies the Bonsai model/runtime work, and [DXVK](https://github.com/doitsujin/dxvk) supplies the graphics translation layer used in the earlier game experiments.

**Colten Steele Studios / Project Dino contributed the P102-specific Linux integration, initialization diagnosis, focused correction, paired-link CUDA validation and application measurements.** Queen's Windows integration and Harry's tensor experiments have their own dated reports. Each result credits the upstream work it uses.

[Public research site](https://headless-fzilvlsgnve-timmywaddell1-140d.wix-site-host.com) · [Linux research area](linux/README.md) · [All issues](https://github.com/Timmywaddell/colten-steele-studios-mining-card-unlock/issues)

*Colten Steele Studios · First publication 21 November 2026 · Updated 21 December 2026, Thailand*
