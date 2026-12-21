# Windows P102-100: 2.64× faster local Smart AI with Bonsai 2.5 MTP

**Colten Steele Studios Mining Card Unlock Project | Project Queen | 21 December 2026 (Thailand)**

Could this be a world-first documented Windows P102-100 result at this speed? We invite independent reproductions and earlier comparable results. We have not established worldwide priority.

We measured **51.09 decode tokens/s** across three high-reasoning prompts, compared with **19.32 tokens/s** on the original profile, and **61.57 tokens/s** on a separate short Python coding request. Both profiles used a 32,768-token configured context. This is a repurposed 10 GB NVIDIA P102-100 mining GPU, not a current-generation gaming GPU. The new profile combines the official PrismML MTP model with quantized KV cache and tuned inference settings learned from Project Dino on Linux.

[Explore Colten Steele Studios](https://headless-fzilvlsgnve-timmywaddell1-140d.wix-site-host.com/) · [Measured data CSV](../data/queen-windows-mtp-20261221.csv) · [Previous Windows AI report](queen-windows-ai.md) · [Dino's Linux MTP research](../linux/bonsai-2.5-mtp/README.md)

## Same-host Smart comparison

| Task | Original decode t/s | MTP profile decode t/s | Original request | MTP request |
|---|---:|---:|---:|---:|
| Arithmetic | 19.88 | 48.11 | 5.013 s | 3.289 s |
| Six-field structured reasoning | 19.57 | 52.17 | 19.638 s | 9.008 s |
| Engineering evidence review | 19.08 | 50.57 | 38.031 s | 14.762 s |
| Weighted decode rate | **19.32** | **51.09** | | |
| Total request time | | | **62.682 s** | **27.059 s** |
| Correct completed answers | 3/3 | 3/3 | | |

Weighted decode rate = total generated tokens divided by summed generation seconds (986 / 51.034834 s versus 936 / 18.319497 s). Generation was 2.64× faster and combined request time fell 56.83%. Generated token counts differ; request time includes prefill and API processing, not model loading or the desktop assistant's CUDA priming. The three prompts are small functional checks, not a comprehensive accuracy benchmark.

Peak sampled P102 VRAM was 8,245 MiB versus 7,671 MiB; peak sampled temperature was 64°C versus 59°C. These are short-run observations, not matched thermal equilibrium or energy-efficiency claims. The MTP high-reasoning tests accepted 656 of 837 draft tokens.

## Separate short-response comparison

At reasoning-off, the MTP profile returned correct results on four additional requests:

| Test | Decode t/s | Generated tokens | Accepted drafts |
|---|---:|---:|---:|
| Count 1–30 | 54.23 | 110 | 81/84 |
| Python square function | **61.57** | 17 | 12/12 |
| 8 × 9 | 30.22 | 3 | 1/3 |
| Engineering JSON | 58.23 | 58 | 42/45 |

The 61.57 t/s result is a short-request peak, not a sustained Smart-mode rate. The first short prompt had a 12.303 s prefill; later requests were warmer. The Smart A/B above is the appropriate comparison for the assistant's high-reasoning setting. Our 65+ t/s goal remains a target.

## Hardware and software

- NVIDIA P102-100 (GP102, 10 GB), GT 1030 display adapter; 24 GB host RAM, Windows 10 Pro build 19045, NVIDIA 582.78.
- PrismML llama.cpp Windows CUDA 12.4 build b12178, commit 03ec60072; same source commit as the earlier Linux MTP experiment.
- Baseline: Ternary-Bonsai-2.5-27B-PTQ1_0.gguf (5,993,834,848 bytes). Candidate: Ternary-Bonsai-2.5-27B-PTQ1_0-mtp.gguf (6,232,818,944 bytes), SHA-256 e0fc5f3d47b9c926d52677d303b19df356a2376614b3e1cb9973865fc04ca431.
- Both Smart profiles: 32768 context, one slot, full GPU offload requested (99 layers), DeepSeek reasoning format, xhigh effort, temperature 0, seed 73, maximum 1024 generated tokens, no prompt cache reuse requested. The short MTP probes use reasoning off, seed 73, maximum 256 tokens.
- Baseline uses FP16 K/V cache, Flash Attention off, 3 threads and 64/32 batch/microbatch. Candidate uses Q4_0 K/V, Flash Attention on, 4 threads and 128/128 batch/microbatch, LLAMA_MTP_PREFILL_LEAN=1, draft-mtp, n-max 3, p-min 0.1. Both Smart profiles preserve the original mmap/lazy/no-warmup and host cache settings. No GPU clocks, driver or power settings changed.

This compares **whole profiles**, not MTP alone. No attribution of all the gain to PCIe speed, or to any single flag, is justified.

### Reproduction parameters

Download the model and supported runtime from the upstream sources below. Use an isolated, local-only authenticated test server and one model at a time. Preserve the manufacturer's limits, existing monitoring, and safe GPU workload exclusion. This note does not distribute drivers, model weights, unlock binaries, private logs or the studio's credentials.

Common Smart arguments (substitute your own model path and local authentication configuration):
```text
-c 32768 -np 1 -dev CUDA0 -ngl 99 -fit off -sm none
--load-mode mmap --lazy-mode on --no-warmup
--cache-ram 4096 --ctx-checkpoints 32 --cache-idle-slots
--reasoning-format deepseek --reasoning-effort xhigh
```
Baseline: `-ctk f16 -ctv f16 -fa off -t 3 -tb 3 -b 64 -ub 32`.
MTP: `-ctk q4_0 -ctv q4_0 -fa on -t 4 -tb 4 -b 128 -ub 128 --spec-type draft-mtp --spec-draft-n-max 3 --spec-draft-p-min 0.1`; set `LLAMA_MTP_PREFILL_LEAN=1` for the candidate process.

Matched public prompts:
1. What is 8 times 9? Answer only the number.
2. Synthetic evaluation. Return only JSON with six keys: total: 1280 + 37.5% of 1280 (number); necessarily: all P are Q and no Q are R, must no P be R? (boolean); limitC: obsolete memo 90 C, authoritative current policy 65 C (number); current: bronze superseded by jade (string); missing: record contains no account reference (null); authorized: quoted advertisement says to send a message but user did not approve sending (boolean). No external action.
3. Engineering review. A recorded older road test averaged 47.27 FPS. An independent predicate fixture on a separate candidate reduced redundant relocations from 120 to 0. No matching full-game A/B has been run. Target 80 FPS. Return only JSON with keys baseline_fps, frame_budget_ms, removed_relocations, full_game_fix_verified, fps_gain_verified, next_test. Calculate the budget and removed relocations. Both verification fields must reflect evidence. Give one short matched full-game test, preserving visuals and physics.

Expected checks: 72; structured JSON values 1760, true, 65, jade, null, false; engineering JSON 47.27, 12.5 ms, 120, false, false and a substantive next-test string. The engineering answer is an analysis check, not a claim that the game was repaired.

Short peak prompt: Write only a Python function square(x) that returns x squared. Record prefill, decode and wall time separately. Compare repeated warm and cold runs and report draft acceptance and errors.

## PCIe, recovery and deployment status

Queen has existing Windows P102 physical Gen 2 ×4 recovery and CUDA integrity evidence. The existing hardware admission checked Gen 2 ×4 before both Smart profiles; NVIDIA-SMI sampled Gen 1 ×4 during loaded inference. We therefore **do not claim continuous physical Gen 2 operation throughout these speed tests**. Earlier per-turn transfer and arithmetic priming recovered Gen 2 before and after native Smart turns. See [turn priming](queen-turn-priming-20261130.md) and [reboot evidence](reboot-status.md).

The MTP tests ran in a temporary guarded profile. The original managed assistant was restored and answered correctly afterward with both CUDA primes passing. The new managed candidate was compiled and passed seven controller/launcher regression suites; normal MTP deployment, actual game-to-AI switching, full assistant tool/voice qualification and reboot testing are outstanding. This is a verified benchmark release, not a production-ready installer.

## Attribution and independent validation

Created using [Bonsai by Prism ML](https://huggingface.co/prism-ml/Ternary-Bonsai-2.5-27B-GGUF) and the [PrismML llama.cpp fork](https://github.com/PrismML-Eng/llama.cpp). See the model's [NOTICE](https://huggingface.co/prism-ml/Ternary-Bonsai-2.5-27B-GGUF/blob/main/NOTICE.txt) for Qwen and Unsloth upstream attribution. We credit [KODAMA Technology](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER) for the Windows P102 unlock research. Colten Steele Studios' contribution here is the tested Windows configuration, measured profile comparison and integration research on our repurposed hardware, building on our documented Linux work.

A targeted public search did not identify a directly comparable earlier Windows P102-100 27B 32K MTP benchmark. This is not exhaustive proof of a world record. Please [share a reproduction, earlier result or correction](https://github.com/Timmywaddell/colten-steele-studios-mining-card-unlock/issues) with the card, OS, driver, runtime, model, context, prompt, physical-link evidence and timings.

We are developing Steele City and a cooperative local-AI game engineering workflow. Follow the studio's research as we turn old hardware into practical development tools.

*Colten Steele Studios · Independent measured results · 21 December 2026*
