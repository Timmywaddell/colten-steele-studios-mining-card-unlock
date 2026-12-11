# NVIDIA P102-100 on Linux: our first recorded stable and usable Gen 2 ×4 result

**Project Dino reached a physical 5.0 GT/s ×4 link on an NVIDIA P102-100 (Pascal GP102), then completed 187 CUDA computation and transfer runs with Gen 2 observed at both ends of the connection.** This Linux mining-GPU milestone approximately doubled measured host–GPU PCIe transfer bandwidth compared with the same session at Gen 1.

The result was recorded on **10 December 2026** with NVIDIA **580.196.07**, Linux **7.0.0-31-generic** and CUDA **12.9**. The evidence below records the physical link, correct computation and usable transfer bandwidth together.

## Results at a glance

| Measurement | Verified result |
|---|---:|
| GPU and direct upstream PCIe link | **5.0 GT/s ×4** at both ends |
| Completed native SM61 / cuBLAS computation programs | **94 passes** |
| Completed transfer programs | **93 passes** |
| Link observations across validation | **563/563 Gen 2 at each end** |
| Observations while a CUDA child was active | **187/187 Gen 2 at each end**, a subset of the 563 |
| Validation duration | **120.044688 seconds** |
| Peak measured GPU temperature | **38°C** |

### Measured PCIe bandwidth

Results use **32 MiB pinned transfers** and decimal GB/s. Each Gen 2 entry is the median of 93 per-run medians.

| Direction | Same-session Gen 1 | Verified Gen 2 | Increase |
|---|---:|---:|---:|
| Host → GPU | 0.8047 GB/s | **1.5508 GB/s** | **92.7%** |
| GPU → host | 0.8354 GB/s | **1.6740 GB/s** | **100.4%** |

The [dated technical report](../../docs/dino-p102-linux-gen2-20261210.md), [measurement CSV](../../data/dino-p102-linux-gen2-20261210.csv), and [sanitized validation JSON](data/cuda-validation-20261210.json) retain the original results and methodology.

## Start here

- **Check your actual PCIe connection:** follow the [read-only verification instructions](REPLICATION.md#1-check-the-card-and-physical-link).
- **Understand and reproduce the measured validation:** use the [CUDA measurement protocol](REPLICATION.md#4-reproduce-the-measurements).
- **Study the successful initialization sequence:** read the [observed activation sequence](OBSERVED-SEQUENCE.md).
- **Inspect the final guarded correction:** the [project-owned C source](research/p102-post-init-once-20261210.c) defaults to hardware-read-only admission checks. Its explicit apply mode is tied to the documented preconditions.

## Tested hardware and software

| Component | Recorded configuration |
|---|---|
| GPU | NVIDIA P102-100, GP102 Pascal, PCI ID `10de:1b07`, approximately 10 GiB VRAM |
| Direct upstream port | Intel `8086:1901` |
| Board and CPU | ASUS B250 Mining Expert; Intel Core i5-7500 |
| Display during the research | Intel integrated graphics |
| Operating system | Ubuntu 24.04.5 LTS |
| Kernel | `7.0.0-31-generic`, x86-64 |
| NVIDIA driver | `580.196.07` |
| CUDA | 12.9, native `sm_61`; recorded nvcc package 12.9.86 |
| Kernel-module build compiler | GCC 13.3.0 |

The [replication guide](REPLICATION.md) documents the accepted same-boot prerequisites and preserves the exact final research source.

## What made the difference

The early driver experiment first exposed Gen 2 and briefly negotiated it, but normal NVIDIA initialization returned the connection to Gen 1. A later snapshot found **seven of eight intended register fields intact**, with one speed-control field changed. Correcting that field while preserving its unrelated bits, then requesting one upstream retrain, produced the accepted Gen 2 result. The subsequent CUDA work demonstrated usable transfers and correct computation on the negotiated link.

## Scope of the achievement

Here, *our first recorded stable and usable result* means this project’s 120.044688-second repeated CUDA validation and preserved working session. Worldwide priority has not been independently established. The final parameters alone are not a complete clean-boot installer.

PCIe link speed, GPU memory clocks, application frame rate and AI token rate are distinct measurements. Later same-session records continued to show Gen 2 ×4, while a separate graphics memory-clock issue remained under investigation. This section reports the verified Linux PCIe/CUDA result; it does not turn it into a claim of doubled FPS or universal game compatibility. Warm/cold reboot qualification and a complete clean-boot installer are separate work.

## Supporting application result

Dino later reached **64.25 tokens/s** with Bonsai 2.5 native MTP, versus **21.38 tokens/s** with MTP disabled on the same Gen 2 platform; a separate repetition reached **64.44 tokens/s**. The [Bonsai optimization guide](../bonsai-2.5-mtp/README.md) publishes the exact runtime, model, settings and original requests.

## Credit and source provenance

This work builds on [KODAMA's P102 Windows research](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER), [mai1346's P104 Linux work](https://github.com/mai1346/p104-gen2), [skbskhud's Pascal experiments](https://github.com/skbskhud/p104-unlock-v3), and [UT8IFG's Linux P104 research](https://github.com/UT8IFG/p104-100-unlock-linux).

Project Dino / Colten Steele Studios contributed the P102-specific integration, rollback correction, initialization measurements, targeted post-initialization correction and paired-link CUDA validation. This area distributes project-owned research source and sanitized results; NVIDIA driver binaries and private machine records are not included.

[Linux research area](../README.md) · [Project home](../../README.md)
