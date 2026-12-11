# Linux mining-GPU research: P102-100 Gen 2 ×4 and local AI

**Our lead Linux achievement is the first recorded stable and usable P102-100 Gen 2 ×4 result in this project, captured on 10 December 2026.** Both physical PCIe endpoints were observed at 5.0 GT/s ×4 in all 563 recorded checks per endpoint, including 187 checks with a CUDA child active. All 187 CUDA programs passed. Pinned host–GPU transfers reached 1.5508 / 1.6740 GB/s, approximately double the same-session Gen 1 measurements.

## P102-100 Gen 2: start with the breakthrough

| Page | What it provides |
|---|---|
| [Result and evidence](p102-gen2/README.md) | Measured achievement, hardware/software configuration, bandwidth and credits |
| [Replication and verification](p102-gen2/REPLICATION.md) | Physical-link checks, source build, observed prerequisites and measurement protocol |
| [Successful initialization sequence](p102-gen2/OBSERVED-SEQUENCE.md) | Driver initialization findings, decisive field correction and source identities |
| [Exact focused C source](p102-gen2/research/p102-post-init-once-20261210.c) | Original guarded final correction, default hardware-read-only |
| [Physical-link reader](p102-gen2/tools/read-pcie-link.py) | Read-only paired endpoint/root observation with JSON output |
| [Validation data](p102-gen2/data/cuda-validation-20261210.json) | Sanitized numeric evidence from the original analysis |

The [original dated report](../docs/dino-p102-linux-gen2-20261210.md) and [CSV](../data/dino-p102-linux-gen2-20261210.csv) remain available as the first published record.

## Supporting application result: Bonsai 2.5 at approximately 65 tokens/s

On Dino's working P102 Linux platform, native MTP produced **64.25 tokens/s** on the recorded counting request, versus **21.38 tokens/s** with MTP disabled. A later repetition reached **64.44 tokens/s**. Both sides already used Gen 2; this is a separate software-optimization comparison.

[Exact Bonsai model/runtime, launch settings and requests](bonsai-2.5-mtp/README.md) · [Original benchmark fields and responses](bonsai-2.5-mtp/bonsai-benchmark-data.json)

## Related Linux research

- [P104-100 Gen 2 and manual after-reboot reactivation](../cards/p104-100.md).
- [CMP 70HX tensor-unlock reproduction and inference](../cards/cmp-70hx.md).
- [Card-specific restart evidence](../docs/reboot-status.md).

[Project home](../README.md) · [Windows P102 research](../cards/p102-100.md) · [Roadmap](../ROADMAP.md)
