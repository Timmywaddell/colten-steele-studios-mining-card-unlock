# Project Dino — physical NVIDIA P102-100 PCIe Gen2 ×4 on Linux, verified with CUDA

**Expanded Linux publication — 12 December 2026:** [Lead result and configuration](../linux/p102-gen2/README.md) · [Replication and verification guide](../linux/p102-gen2/REPLICATION.md) · [Observed initialization sequence and exact source](../linux/p102-gen2/OBSERVED-SEQUENCE.md) · [Supporting Dino Bonsai 2.5 optimization](../linux/bonsai-2.5-mtp/README.md). This dated report preserves the original result.

**Colten Steele Studios — 10 December 2026 | Live engineering milestone**

We measured a real 5.0 GT/s ×4 PCIe link on a Pascal GP102 P102-100 mining GPU under Linux, with pinned host/device CUDA transfers and numerical computation verification. This is our first documented live Linux P102 result and a **potential first publicly documented combination** of this card, NVIDIA R580.196.07, Linux 7.0.0-31, the post-initialization correction and the measured workload below. Searches for earlier reports found Linux P104 and Windows P102 results, but global priority is not established. Earlier P102 Linux reports may exist; we welcome dated counterexamples and independent replication.

## Measured result

| Metric | Result |
|---|---:|
| Physical GPU and upstream link | 5.0 GT/s ×4 (raw LNKSTA 0x1042 at both ends) |
| Repeated CUDA validation | 120.044688 seconds |
| Native SM61 and cuBLAS checks | 94 successful runs |
| Transfer program | 93 successful runs |
| Link samples during entire validation | 563/563 Gen2 at each endpoint |
| Samples with workload child active (subset) | 187/187 Gen2 at each endpoint |
| Peak GPU temperature | 38°C |
| Recorded power limit | 250 W |
| Recorded GPU fan target and speed | 100% |
| Endpoint AER totals | 0 correctable, 0 nonfatal, 0 fatal |
| Newly detected Xid/AER lines | None in captured interval |

Final readback at 12:43:50 UTC still showed physical Gen2 ×4 at both ends. Root-port AER counters were unavailable, not measured zero. Sampling cannot exclude all between-sample transitions.

### Pinned CUDA transfer results (decimal GB/s)

| 32 MiB | Same-boot Gen1 | Gen2 | Increase |
|---|---:|---:|---:|
| Host → device | 0.8047 | 1.5508 | 92.7% |
| Device → host | 0.8354 | 1.6740 | 100.4% |

Gen2 entries are medians of 93 per-run medians; measured ranges 1.5404–1.5510 and 1.6454–1.7050 GB/s respectively. At 1 MiB: 1.5462/1.6688; at 8 MiB: 1.5511/1.6741 GB/s H2D/D2H. Each direction and size used five timing repetitions. Round-trip integrity was checked before each timed series, not after every individual timed transfer. The smoke program verified 8,192 exact native SM61 results and cuBLAS SGEMM numerical correctness. These are PCIe bandwidth gains, not claims of doubled AI inference or FPS.

## Test environment

- NVIDIA P102-100 (GP102 Pascal, device 10de:1b07, approximately 10 GiB VRAM), Intel CPU-attached root port 8086:1901; ASUS B250 Mining Expert, Intel Core i5-7500; Intel integrated display.
- Linux 7.0.0-31-generic, proprietary NVIDIA R580.196.07, CUDA 12.9 native sm_61. One tested GPU and direct upstream link. No VBIOS flash, hardware lane widening or Gen3 claim.
- Original installed NVIDIA module remained unchanged; experimental drivers were temporary in-memory loads. No automatic boot unlock installed.

## Investigation and the decisive observation

1. A card-specific early PCI probe integration was developed in an isolated NVIDIA kernel shim copy. It executed after BAR ownership but before private RM initialization, default off, with checked masked operations, explicit identity and rollback bookkeeping. This adapts prior P102 Windows research and P104 Linux techniques, not a new invention of the underlying register recipe.
2. The corrected early-only candidate produced raw 0x1042 at both ends immediately after insertion, but later initialization returned both to 0x1041. CUDA computation worked at Gen1 throughput. Capability advertising and idle Gen2 were not enough.
3. A retention-patched candidate, based on the historical P104 two-byte mode-selection hypothesis, failed its early retrain acceptance. Non-retrain rollback callbacks completed, but physical retrain was not certified reversible. The endpoint still advertised Gen2. The same candidate was subsequently loaded with the early hook disabled and the two historical Gen2 policy keys enabled; CUDA remained at Gen1.
4. A read-only post-initialization snapshot found seven of the eight intended P102 register fields still matched. The speed control field at 0x8c040 did not: masked value 0x00080000 versus the intended 0x00040000 under mask 0x000c0000. On this card the observed full word was 0x20585800. That is an observed mismatch, not a traced attribution of which internal NVIDIA operation changed it.
5. In an owner-attended, cool/idle, single-attempt test on this exact hardware, a guarded field correction preserving unrelated bits and one root-link retrain restored both ends to 0x1042. Five consecutive initial observations matched. The subsequent 120-second repeated CUDA validation passed, and the post-test read-only snapshot confirmed the intended eight fields. The live correction did not claim serialization with NVIDIA internal power-management activity.

The successful sequence inherited state established by earlier same-boot trials. We have **not** established a clean-boot one-step recipe, independently isolated the necessity of each retention/policy change, or validated warm/cold reboot recovery, suspend/resume, or continuous heavy compute. This is a dated experimental result, not a universal installer or recommendation to write PCI registers on a running GPU. A reset may erase volatile state. Do not use the P104 procedure on P102 or repeat live writes without verifying identity, exclusive workload ownership, thermal monitoring, recovery and permissions. Keep OS protections intact.

## Evidence and replication

The [sanitized summary CSV](../data/dino-p102-linux-gen2-20261210.csv) records the actual Gen1 comparison and Gen2 aggregate measurement. The original internal archive is preserved under SHA-256 `a6d9c1bdc581c4da7ef35ca0824e8e97bdcbfad8cd8c7429418f2d99a059c2af` as a commitment to the preserved evidence, not a publicly downloadable binary. It includes individual test output, timestamps, link samples, cooling telemetry and kernel logs. Private system identifiers, credentials, third-party binaries and raw office logs are not redistributed. Public release of an executable or portable patch requires separate licensing and reproduction review.

For independent evidence, report exact hardware/driver/kernel, actual link status at both ends, matched pinned bandwidth and computation checks, temperatures, errors and post-reboot outcome. Distinguish capability from negotiated speed, and failures from passes. Please report prior documented P102 Linux results with dates and links.

## Credit

- [KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER): P102-specific Windows register recipe and measured Gen2.
- [mai1346/p104-gen2](https://github.com/mai1346/p104-gen2): Linux P104 driver policy, retention-patch and probe-based work.
- [skbskhud/p104-unlock-v3](https://github.com/skbskhud/p104-unlock-v3): earlier Pascal Windows experiments.
- [UT8IFG/p104-100-unlock-linux](https://github.com/UT8IFG/p104-100-unlock-linux): Linux P104 userspace research.
- Colten Steele Studios / Project Dino (Dino Dev 9th and Queen Dev 4th): card-specific integration, rollback improvements, attended phase-by-phase diagnosis, post-init correction, measured paired link samples and CUDA verification.

*Published as experimental research. No assertion of universal safety or absolute worldwide priority.*
