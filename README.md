# Colten Steele Studios Mining Card Unlock Project

## New — 10 December 2026: Project Dino P102-100 on Linux

**Physical PCIe Gen2 ×4 under CUDA verified:** both GPU and upstream port at 5 GT/s ×4, 120 seconds of repeated checks, 94/94 compute and 93/93 transfer-program passes. 32 MiB H2D 0.8047 → **1.5508 GB/s**, D2H 0.8354 → **1.6740 GB/s**. All 563 samples per endpoint remained Gen2; peak 38°C, 100% recorded fan, 250 W limit. This is a potential first documented configuration, not proven global priority or reboot persistence. [Technical report and prior art](docs/dino-p102-linux-gen2-20261210.md) · [Sanitized benchmark CSV](data/dino-p102-linux-gen2-20261210.csv).


## $42 mining GPU. Full 27B AI. 1080p Windows gaming.

**NEW — 30 November 2026: nearly 20 tokens/s and automatic CUDA integrity checks between replies.** [See the new live benchmark and replication challenge](docs/queen-turn-priming-20261130.md).

**Project Queen:** an approximately $198 secondhand Windows workstation combining a P102-100, a GT 1030, and just 8 GB of system RAM.

| What we achieved | Evidence |
|---|---|
| Bonsai 2.5 27B on the P102-100 | **19.86 tokens/s** short decode sample; earlier 18.94 tokens/s, 32K configured context |
| Automatic per-turn CUDA integrity checks | **11 successful checks** (8 before requests, 3 after replies); both physical PCIe ends Gen2 x4 at completion |
| Two independent local AI engines | Earlier co-resident CUDA Whisper on GT 1030 alongside Bonsai; now manual-only startup |
| Memory optimization | Approximately 5.5 GiB available RAM in a later dual-AI snapshot |
| Windows mining-GPU PCIe Gen2 x4 | **3,049/3,049 sampled physical endpoint/root observations** over 2 h 36 min |
| GTA V on the same Windows PC | **70–75 FPS at 1080p**, owner-observed, not a controlled average |
| Original game development | Godot Vulkan city and traffic functionality verified |
| Automatic Windows Gen2 recovery | One measured restart/sign-in with CUDA integrity PASS |

**Potential first documented combination:** Windows mining-GPU gaming, original game development, full 27B local AI and independent GPU speech on this low-cost configuration. Our measured results are documented; global priority remains open to independent evidence. We credit the original unlock and AI projects.

**Reproduce it:** [Exact configuration and commands](docs/queen-windows-ai.md) · [Benchmark CSV](data/queen-ai-20261128.csv) · [Full PCIe trace](data/queen-physical-pcie-20261128.csv) · [Windows gaming guide](cards/p102-100.md) · [Join the community replication challenge](https://github.com/Timmywaddell/colten-steele-studios-mining-card-unlock/issues/1).

*Prices are approximate historical USD equivalents, including reused equipment. No universal installer, full-length context benchmark or absolute world-first claim.*

---

**Three documented experimental mining-GPU milestones:** Queen's P102-100 automatically recovered Gen2 ×4 after a Windows restart/sign-in with passing PCI and CUDA checks;  the P104-100 physically regained PCIe Gen2 ×4 after reboot through a guarded manual reactivation, while the CMP 70HX reproduced a GA104 tensor-unlock procedure across two Linux USB boots, retained the intended unlocked selector values after NVIDIA/CUDA initialization, and performed real BF16/FP16 tensor calculations and AI inference.

**Public research site:** [Colten Steele Studios Mining Card Unlock Project](https://headless-fzilvlsgnve-timmywaddell1-140d.wix-site-host.com)

This repository is organized **by card and by test**. We distinguish an upstream method we reproduced from a method we invented, a functional unlock-state observation from a proven performance gain, and direct PCIe bandwidth from application performance. **See the [reboot and restart evidence table](docs/reboot-status.md)** for the precise difference between P104's verified manual after-reboot activation and CMP 70HX's successful unlock reproduction on separate boot media.

## Latest update — 30 November 2026: from successful first answer to repeatable local AI

A live application now automatically runs bounded CUDA transfer and arithmetic checks before a request and after a complete reply. All eight pre-request checks and three of four post-reply opportunities passed; one was safely skipped while a connection was active. A short model task reached **19.86 decode tokens/s**. Four of eight logged turns ended at the output-length limit, so reliable completion and elimination of the initial low-clock phase remain open.

- [New technical report: automatic per-turn priming, measured results and limitations](docs/queen-turn-priming-20261130.md)
- [Sanitized live event CSV](data/queen-turn-priming-20261129.csv)

We may be among the first to document this particular low-cost Windows mining-GPU gaming, Godot, 27B local AI and per-turn physical PCIe/CUDA verification combination. Global priority is not established. Our goal is independent reproduction, not an unsupported world-first label.

## Earlier update — 28 November 2026: Project Queen, from mining GPU to local AI workstation

**Full 27B reasoning on a $42 mining GPU.** In the 28 November configuration, Queen ran Bonsai 2.5 27B with 32K configured context on the P102-100, plus persistent CUDA Whisper on a separate GT 1030, on Windows with only 8 GB RAM. Measured decode: 18.94 tokens/s. A later snapshot retained ~5.5 GiB available RAM with both engines resident. That run recorded 3,049/3,049 sampled physical Gen2 x4 observations across 2 h 36 min.

- [Queen Windows AI: measured results, exact configuration and replication recipe](docs/queen-windows-ai.md)
- [Measurement CSV](data/queen-ai-20261128.csv) · [Complete 3,049-row sanitized PCIe trace](data/queen-physical-pcie-20261128.csv)
- [Replicate, report a failure or correct our findings](https://github.com/Timmywaddell/colten-steele-studios-mining-card-unlock/issues)

We might be among the first to document this particular Windows mining-GPU gaming, Godot and dual-GPU AI configuration; worldwide precedence is unverified. No MTP speed claim, full-context recall claim, or measured Blender performance yet. The complete new AI/game reboot sequence still needs fresh acceptance.

## Earlier update — 27 November 2026

**Project Queen:** a $42 P102-100 mining GPU is rendering GTA V at 1080p under Windows and powering our original Godot city development environment. See the [Windows gaming and Godot report](cards/p102-100.md) for observed frame rates, measured PCIe transfers, limitations and the new [local AI research](docs/queen-windows-ai.md). Independent reproductions and studio development collaborations are welcome.

**Reboot success — 27 November:** automatic Windows logon recovery restored Gen2 ×4 at both PCI ends; five pinned CUDA trials passed at 1.542–1.551 GB/s H2D and 1.669–1.673 GB/s D2H, with zero arithmetic errors. The owner confirmed everything working after reboot. [Read the measured acceptance record](docs/reboot-status.md#verified-windows-reboot-recovery--27-november-2026).

## Budget gaming and local AI workstations — three systems, about $686 in recorded spending

| Workstation | Mining GPU | GPU purchase | Recorded system/project cost | Demonstrated work |
|---|---|---:|---:|---|
| Dino | P104-100 8 GB | $24 | $185 | Linux gaming, PCIe research |
| Harry | CMP 70HX 8 GB | $41 | $303 | Tensor compute and local AI inference |
| Queen | P102-100 10 GB | $42 | $198 | Windows gaming, Godot, 27B local AI + GPU speech |
| **Total** | | | **$686** | |

**Dino:** motherboard with 8 GB RAM and cooler $29; CPU $41; P104 $24; SSD $17; PSU $41; three fans $2; case $29. Mechanical drives, cabling and remaining components supplied free.

**Harry:** motherboard, CPU, 16 GB RAM and cooler bundle $97; CMP 70HX $41; case $35; GTX 1660 Super $94; PSU $35.

**Queen:** earlier project spending $153 updated committed total $198 including NVMe, delivery and a $6 Studio replacement PSU. GT 1030, fans, mechanical drives, keyboard and mouse supplied free.

All prices are approximate US-dollar equivalents of historical recorded spending, converted using the 27 November 2026 closing exchange rate. Rounded amounts may not sum exactly; reused/free components are not assigned a retail value.

Prices are owner-confirmed historical expenditure expressed in approximate USD, with Queen's total supported by the project ledger; not independently audited receipts or current retail replacement costs. Reused/free equipment is not valued at market price. Queen's AI measurements are now [published separately](docs/queen-windows-ai.md).

## Reversible, restart-recoverable research — our engineering standard

Our goal is working solutions that survive ordinary use, with documented recovery after restart rather than one-off demonstrations. Dino and Harry have working Windows and Linux installations according to the owner; their Linux unlock evidence is documented separately. Dino demonstrated manual Gen2 recovery after reboot, Harry reproduced tensor unlocking on two Linux boot environments, and Queen demonstrated reversible Gen2 transfer behavior during a Windows session alongside GTA V and Godot rendering. The owner subsequently confirms automatic Linux tensor-unlock recovery on Harry, Linux Gen2 recovery on Dino, and a rebootable Windows unlock setup on Queen. Queen has now passed that gate for one Windows restart/sign-in: fresh endpoint/root Gen2 ×4, transfer integrity PASS and zero CUDA arithmetic errors. Repeated-cycle and cold-power-cycle qualification remain open; Harry's automatic recovery retains its separate owner-reported classification. We may be among the first to document this particular combination, but global priority is unverified. See the [recovery evidence matrix](docs/reboot-status.md) for exactly what each card has demonstrated.

## Research index

| Card | Research status | Evidence | Report |
|---|---|---|---|
| NVIDIA P104-100 8 GB (GP104) | **Reproduced:** real PCIe Gen1 x4 → Gen2 x4; repeated after reboot/manual activation | Raw PCIe LNKSTA, CUDA pinned host-transfer rates, checksum-safe test | [Research note 01](cards/p104-100.md) |
| NVIDIA CMP 70HX 8 GB (GA104) | **Unlocked state and tensor compute verified:** Zagitta method completed on two separate Linux USB boots; intended selector values read back after driver/CUDA; BF16/FP16 and Qwen3 work | Independent read-only PLM/SS0/SS1 values, BF16/FP16 CUDA arithmetic, Qwen3 inference. **No factory-locked-vs-unlocked speed gain measured** | [Research note 02](cards/cmp-70hx.md) |
| NVIDIA P102-100 10 GB (GP102) | **Windows automatic Gen2 reboot recovery verified**, alongside GTA V, Godot rendering and new 27B AI evidence | ~70–75 FPS GTA V at 1080p (owner observed); ~1.54 GB/s H2D and ~1.70 GB/s D2H; Godot Vulkan city and traffic functional | [Research note 03](cards/p102-100.md) |
| Other CMP/P-series | Planned | No result | [Test queue](ROADMAP.md) |

## Key measured achievement: P104-100

| Stage | PCIe link | Pinned host→device | Pinned device→host |
|---|---|---:|---:|
| Original | Gen1 x4 | 0.784 GB/s | 0.830 GB/s |
| First validated Gen2 | Gen2 x4 | 1.544 GB/s | 1.665 GB/s |
| Independent Gen2 repeat | Gen2 x4 | 1.536 GB/s | 1.672 GB/s |
| Reboot + manual reactivation | Gen2 x4 | 1.544 GB/s | 1.669 GB/s |

**Interpretation:** approximately 1.97x H2D and 2.01x D2H *PCIe transfer* bandwidth. Not 2x tokens/s, FPS, tensor arithmetic or GPU VRAM bandwidth. Read the [measurement method](docs/methodology.md) and [CSV](data/p104-gen2-bandwidth.csv).

## CMP 70HX is a different experiment

**The CMP 70HX tensor unlock is a confirmed working experimental result**, not merely a kernel message: the prior-art [Zagitta gpu-unlock](https://github.com/Zagitta/gpu-unlock) procedure succeeded on two independent Linux USB boots (Lexar and SanDisk), then read-only hardware-register checks after NVIDIA driver and CUDA initialization on the SanDisk setup matched all intended PLM/SS0/SS1 unlocked selector values with GSP disabled. BF16/FP16 tensor calculations and real Qwen3 local inference completed. **The missing element is a matched factory-locked performance baseline**; that prevents us quantifying an unlock-caused speedup or claiming a world-first invention. We have also not demonstrated automatic reactivation after every reboot. The CMP's PCIe remained Gen1 x4. See [CMP 70HX observed performance](data/cmp70hx-observed.csv) and [the three independently read back unlocked feature selectors](data/cmp70hx-unlocked-selectors.csv).

## Replicate our budget mining GPU research

| Test system | Motherboard / BIOS | Operating system and driver |
|---|---|---|
| Dino / P104-100 | ASUS B250 Mining Expert; motherboard BIOS revision pending confirmation; GPU VBIOS 86.04.7A.00.19 | Ubuntu 24.04.5.1, kernel 7.0.0-31-generic, NVIDIA 580.196.07 |
| Harry / CMP 70HX | Gigabyte Z270X Ultra Gaming; motherboard BIOS revision pending confirmation | Ubuntu 24.04.5, kernel 7.0.0-31-generic, NVIDIA 580.178.04 for the post-bind selector test |
| Queen / P102-100 + GT 1030 | ASRock B365 Pro4; AMI P1.00 (live readback, 27 November) | Windows 10 Pro build 19045, NVIDIA 582.78 (32.0.15.8278), game-local DXVK 2.6.2 |

The [P104 recovery report](cards/p104-100.md), [CMP tensor report](cards/cmp-70hx.md), [Windows dual-GPU checklist](cards/p102-100.md#reproduce-the-windows-dual-gpu-approach) and [recovery evidence matrix](docs/reboot-status.md) describe the card-specific workflow. For independent replication: (1) record exact board, BIOS/VBIOS, OS, GPU and driver; (2) preserve a known-good backup and normal boot path; (3) capture baseline transfer or compute results; (4) follow the applicable upstream project's documented prerequisites and recovery guidance, not another card's procedure; (5) verify actual GPU identity, link state or functional tensor computation and numerical integrity; (6) verify restart recovery and repeat the same workload. Keep security protections intact; stop if the system becomes unstable. Queen's dated automatic restart sequence and results are documented in the recovery evidence matrix. A portable installer and independent reproduction on another machine are not yet released.

**Prior art and our contribution:** [mai1346/p104-gen2](https://github.com/mai1346/p104-gen2) and earlier P104 researchers established the Gen2 technique; [Zagitta/gpu-unlock](https://github.com/Zagitta/gpu-unlock) established the GA104 tensor method; [KODAMA Technology](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER) published P102 Gen2 work; [DXVK](https://github.com/doitsujin/dxvk) provides the graphics translation layer. Our contribution is the card-specific integration, guarded recovery, independently measured transfers, functional tensor tests, Windows dual-GPU GTA V and Godot demonstration, and budget build evidence. We may be among the first to document this particular combination; global priority is not established.

**Help the community:** [Submit a replication report or correction](https://github.com/Timmywaddell/colten-steele-studios-mining-card-unlock/issues). Include GPU and board models, BIOS/VBIOS, driver and OS/kernel versions, baseline and after-test measurements, restart outcome (manual or automatic), temperatures, and sanitized errors or logs. Include failures as well as successes. Remove credentials, private IPs, serial numbers, personal paths and payment details. Please do not upload copyrighted driver/game binaries or unreviewed kernel tools. We welcome independent reproductions and development collaborations.

## Attribution

The original P104 Linux Gen2 method was developed by [mai1346/p104-gen2](https://github.com/mai1346/p104-gen2), building on earlier work including [WJNKAC](https://github.com/WJNKAC) and [skbskhud/p104-unlock-v3](https://github.com/skbskhud/p104-unlock-v3). The GA104 tensor-unlock implementation belongs to [Zagitta/gpu-unlock](https://github.com/Zagitta/gpu-unlock). Additional mining-card graphics work exists in [Icyoung/cmpunlocker](https://github.com/Icyoung/cmpunlocker). Their upstream work is not our invention.

Our own contribution is **independent test evidence**, including an ASUS B250 + Linux 7.0/NVIDIA 580.196.07 P104 reproduction, fan-safe manual reactivation after reboot, repeated measurements, and specific local CMP 70HX observations with explicit limitations.

## Experimental caution

These are high-risk, version-specific hardware experiments, not universal installation instructions. Changing PCIe registers, rebinding a GPU, or modifying NVIDIA driver modules can hang a machine. **Do not run upstream installers unchanged on different GPUs, drivers or PCI addresses.** We are not publishing private host credentials, device serial numbers, personal screenshots or raw Office logs.

No original driver blobs, firmware dumps, third-party copyrighted files, passwords or private keys are included. The absence of a dedicated license means that reuse permissions beyond ordinary GitHub viewing and forking have not been granted; the project owner can choose licenses later.

*Colten Steele Studios · First publication 21 November 2026*

