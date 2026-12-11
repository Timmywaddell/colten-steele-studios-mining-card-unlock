# Mining-GPU research roadmap

## Completed milestones

| Platform | Published achievement |
|---|---|
| **Dino P102-100, Linux** | **Physical Gen 2 ×4 at both ends, 187 passing CUDA programs and approximately doubled pinned PCIe transfer bandwidth** — [10 December result](linux/p102-gen2/README.md) |
| Dino Bonsai 2.5 | Native MTP **21.38 → 64.25 tokens/s** on the matched counting request, with a later **64.44 tokens/s** repetition — [profile and data](linux/bonsai-2.5-mtp/README.md) |
| Queen P102-100, Windows | GTA V / Godot rendering, 27B local AI and one measured automatic Gen 2 recovery after restart — [P102 record](cards/p102-100.md) |
| Queen Mobile Legends | **1080p P102 rendering**, verified Gen 2 ×4, BlueStacks settings and installed AI/game resource-sharing integration — [12 December update](docs/queen-mobile-legends-p102-1080p-20261212.md) |
| P104-100, Linux | Gen 2 ×4 transfer measurements and manual reactivation after reboot — [report](cards/p104-100.md) |
| CMP 70HX, Linux | Reproduced unlocked feature selectors, BF16/FP16 tensor computation and local inference — [report](cards/cmp-70hx.md) |

## P102-100 Linux follow-up

The PCIe/CUDA milestone is achieved. Next work is to isolate the required initialization steps into a qualified clean-boot procedure, record warm/cold restart reproduction, and test an independently prepared matching machine. The current guide preserves the observed same-boot sequence and exact final correction source.

Investigate the separate low graphics-memory-clock behavior without conflating it with the physical Gen 2 link. Record controlled game frame times and repeatable AI prompts with loaded clocks, power and thermal conditions. The published MTP comparison already provides a precise starting profile; broader task, context-length and repeatability measurements remain useful extensions.

## Queen Windows follow-up

Complete a live running-AI → Mobile Legends → AI return cycle through the installed controller. Measure a repeated in-match route at the published 1080p settings after game resource downloads finish. Keep network latency, menu FPS and match frame times separate. Extend the existing measured Windows restart result with repeated warm/cold cycles.

## P104-100 follow-up

Add controlled in-engine FPS and 1% lows with a frame-time tool, plus repeated temperature-monitored AI inference. Preserve the original direct PCIe-transfer finding and the separate gameplay spot readings. Display refresh or window-update rates are not engine FPS.

## CMP 70HX follow-up

Obtain a matched same-hardware locked/unlocked comparison while preserving the working environment. Further characterize CUDA GEMM, Qwen3 prompt/decode rates, clocks, power and temperature. The existing unpaired 37.5 TFLOPS observation is not a measured twofold unlock gain.

## Other mining GPUs

CMP 30HX, P106 and other cards require their own device identity, initialization method and workload validation. P102, P104 and CMP procedures are recorded as separate experiments.

[Project home](README.md) · [Linux area](linux/README.md) · [Contribution guide](CONTRIBUTING.md)
