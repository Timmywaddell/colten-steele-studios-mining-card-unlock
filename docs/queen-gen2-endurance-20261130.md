# Project Queen: a $42 mining GPU becomes a reboot-recoverable Windows AI and game-development workstation

**Colten Steele Studios — research update, 30 November 2026 (Thailand)**

Old hardware. New possibilities. A mining card with no display output is now powering a 27-billion-parameter local AI assistant, Windows gaming and our original Godot game-development work.

**To our knowledge, this is the first public report of this exact integrated configuration:** a P102-100 10 GB mining GPU on Windows, physically measured PCIe Gen2 x4, verified automatic recovery after a Windows restart/sign-in, multi-hour Gen2 observations with the AI server resident, Ternary Bonsai 2.5 27B configured for 32K context, GTA V and Godot on the same low-cost workstation, and automatic per-turn CUDA priming. We invite earlier evidence, independent reproductions and improvements. This is a qualified priority claim, not an assertion that we invented the underlying PCIe unlock, that nobody previously ran AI on a mining card, or that all workloads ran simultaneously.

## The evidence

| Observation | Measured result |
|---|---|
| 28 Nov UTC, session 1 | 12 h 15 min monitored; 14,303/14,344 Gen2 samples; 41 Gen1 samples |
| Longest all-Gen2 streak in session 1 | 8 h 05 min 00.95 s; 9,458 consecutive Gen2 observations (10:32:38.529–18:37:39.483 UTC) |
| 28–29 Nov UTC, session 2 | 9 h 49 min 51 s monitored; 11,393/11,394 Gen2 samples; one Gen1 sample |
| Longest all-Gen2 streak in session 2 | 9 h 48 min 24.79 s; 11,367 consecutive Gen2 observations (23:09:36.359–08:58:01.151 UTC) |
| Earlier Windows restart/sign-in | Automatic Gen2 recovery; CUDA transfer and arithmetic integrity PASS; H2D 1.542–1.551 GB/s; D2H 1.669–1.673 GB/s |
| Earlier plain Bonsai decode | 18.94 tokens/s, 32K configured |
| Latest completed conversational trial | +105 MHz core / +402 MHz memory; 3,415 prompt tokens at 50.42 t/s; 481 generated tokens at 17.46 t/s; 95.21 s inference; 883 visible characters; finish=stop |
| Latest conversational PCIe trace | Two observed Gen1 fallback samples, each followed by Gen2 at the next sample; no claim of zero dips |
| Latest automatic CUDA priming | Transfer and arithmetic PASS before and after the completed turn; 2.186 s and 2.695 s |
| GTA V | 70–75 FPS at 1080p, owner-observed in earlier tests, not a controlled average |
| Godot | Original city Vulkan and traffic functionality demonstrated; earlier owner-observed 50–60 FPS with drops |

The two long sessions contained nine and one completed server inference tasks respectively, across the complete sessions. The server was resident; these are not eight or nine hours of uninterrupted full GPU compute. Physical link observations are sampled approximately every three seconds and cannot rule out shorter unobserved transitions. The earlier restart, gaming, Godot and AI tests were separate workloads on the same machine. The latest complete integrated reboot/game-switch sequence and sustained loaded endurance qualification remain open. Full 32K context recall was not benchmarked. These are studio measurements, not independent peer review.

## What changed in the 29–30 November interactive session

We added a single-flight CUDA transfer and arithmetic integrity check before a conversational turn when needed and after a successfully completed response. The latter can run while the already-generated answer is spoken. The controller checks cooling, workload state, GPU availability and temperature; it does not deliberately retrain PCIe during inference. Both ends of the physical link are checked separately from NVIDIA's management-reported link generation.

Short Gen1 fallbacks still occur. The aim is reliable recovery and useful performance, not a misleading claim that every moment is Gen2. In particular, we observed five Gen1 fallback samples in a trial at +120 core/+456 memory. Raising clocks did not yield a convincing decode-speed gain; the earlier stock plain-decode result is faster than the latest long conversational decode, under different workloads. Our preferred next endurance candidate is +105/+402, not the highest slider settings. Several normal-chat runs exhausted their 2,048-token output allowances with no visible answer. Deep mode and a later completed turn demonstrated that the hardware can deliver an answer; a dedicated adaptive reasoning/answer budget is still being validated and has not been deployed.

## Replicate it — start here

1. Record your exact mining GPU, board, BIOS/VBIOS, NVIDIA driver and Windows version. Queen uses a P102-100 10 GB, GT 1030 2 GB, i3-9100F, ASRock B365 Pro4, 8 GB RAM, Windows 10 Pro build 19045 and NVIDIA 582.78 in WDDM mode. Keep a recovery backup, normal boot path and security protections intact.
2. Read the [original KODAMA Windows P102 Gen2 project](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER) and our [version-pinned Windows guide](queen-windows-ai.md). Follow the appropriate upstream requirements only on compatible hardware. Confirm the actual endpoint and root-port link status and measure host/device transfers and CUDA integrity. Do not rely on declared capability or GPU-Z/NVIDIA management reporting alone.
3. Follow our [exact Bonsai model and runtime configuration](queen-windows-ai.md#replication-recipe). The 27B PTQ1_0 model is provided by PrismML; Queen uses the prism-b12178 CUDA 12.4 runtime, 32,768 configured context, one inference slot and the P102. Use your own private local server key; do not expose the server.
4. Start with stock clocks. Log physical link, temperatures, power, prompt processing, generation, completion and integrity. Verify idle and loaded behavior separately. Use the same prompt, history, reasoning settings and token count for controlled comparisons. Queen's experimental 250 W limit, 100% fans and 80 C automatic AI cutoff are **not universal safety recommendations**; keep your own verified safe limits.
5. Reproduce the pre/post-turn priming design: serialize checks with inference, require a cool and idle GPU and available VRAM, run bounded checksum/transfer and arithmetic verification, record elapsed time and both PCIe ends, skip rather than compete with inference, and preserve rollback. The integrated controller and helper binaries are not yet a released portable installer.
6. Stop the idle AI workload before gaming, verify VRAM release, launch games legally using the [Windows gaming guide](../cards/p102-100.md), exit normally and restore AI. Never force-close a game or run hardware tests concurrently with it.
7. Restart and verify cooling, PCIe physical state, CUDA correctness and model readiness again. Record all failures as well as successes. Compare results to the [earlier reboot evidence](reboot-status.md).

## Build with us

Have a P102, P104, P106 or CMP card sitting unused? We want your results, even if your hardware behaves differently. Share card/board/driver versions, exact model and context, PCIe transfer data, prompt/decode timing, cold and warm reboot results, temperatures and sanitized logs. Tell us if you know an earlier public demonstration of the same combination. Help us improve the open research, simplify replication and turn discarded mining hardware into useful low-cost Windows AI and gaming systems.

[Join the replication challenge](https://github.com/Timmywaddell/colten-steele-studios-mining-card-unlock/issues/1) · [Full original Queen report](queen-windows-ai.md) · [Studio website](https://headless-fzilvlsgnve-timmywaddell1-140d.wix-site-host.com)

## Attribution and priority

[KODAMA Technology](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER) already documents a Windows P102 Gen2 keeper and automatic startup. [skbskhud](https://github.com/skbskhud/p104-unlock-v3) documents Windows P104 Gen2 recovery and physical transfer measurements. We credit their work and do not claim to have invented Windows mining-card Gen2. [PrismML](https://github.com/PrismML-Eng/Bonsai-demo), [llama.cpp](https://github.com/ggml-org/llama.cpp), [DXVK](https://github.com/doitsujin/dxvk), [Godot](https://godotengine.org/) and [whisper.cpp](https://github.com/ggml-org/whisper.cpp) provide the underlying model/runtime/graphics/speech technologies. Our contribution is the integrated, measured Windows workstation and guarded per-turn workflow. Public search did not locate an earlier report matching all the listed criteria; it is not exhaustive. No proprietary binaries, credentials or private logs are distributed. A separately sanitized extended trace is still to be released.

*Prior report and published 3,049-row physical trace: [28 November research release](queen-windows-ai.md).*