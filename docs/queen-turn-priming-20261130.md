# Project Queen: a $42 mining GPU, 27B local AI and automatic CUDA checks between replies

**Colten Steele Studios | 30 November 2026 research update (measurements 29 November UTC)**

What if the graphics card retired from mining could also be the reasoning engine in a local AI game studio? Our approximately $198 secondhand Windows workstation has already demonstrated 1080p GTA V, original Godot development, and the full Ternary Bonsai 2.5 27B model in a 32,768-token configured context. The next challenge is making it dependable across real conversations, not merely a successful first benchmark.

## New measured milestone

An updated native Queen assistant now invokes the existing small CUDA transfer-integrity and arithmetic checks before model requests and after successfully completed responses. The post-response check is intended to prime the GPU during the spoken-answer interval, without reloading the model or running an unrestricted background stress test.

| Live observation | Result |
|---|---:|
| Successful pre-request checks | **8/8** |
| Successful post-response checks | **3/4** (one safely skipped: connection still active) |
| Transfer and arithmetic integrity | **11/11 executed checks reported PASS** |
| Physical PCIe endpoint and upstream bridge | Gen2 x4 sampled at all 11 successful check completions |
| Pre-request check time | 2.143–2.302 s |
| Post-response check time | 2.695–3.899 s |
| Short model task, 47 evaluated prompt tokens + 67 generated | **19.86 decode tokens/s**, 7.032 s server total |
| Longer model task, 3,415 evaluated prompt tokens + 481 generated | 17.46 decode tokens/s, 95.211 s server total |

The source is the live application priming log and local model timing log, not a simulated benchmark. [Download the sanitized 20-row event record](../data/queen-turn-priming-20261129.csv). Timing is server-side, excludes speech and other UI overhead, and is not a matched before/after speedup comparison.

## Why this matters: real failure analysis, not a cherry-picked demo

In earlier repeated conversational turns we observed the P102 core at approximately 442–455 MHz and 80–86 W before it recovered to about 1,800 MHz and 200–215 W. Both physical PCIe ends sometimes reported Gen2 x4 even during the low-clock phase. This means a Gen2 link sample alone does not certify full inference performance. A separate earlier thermal cancellation at 65 C was identified in the application; after the experimental software cutoff change, a later completed response reached a sampled 68 C and the owner heard the spoken reply. This is a recorded laboratory observation, not a recommended temperature setting for other cards.

The updated application deliberately avoids competing with an active model request and retains cooling, VRAM and bounded-execution admission gates. It uses the existing CUDA checks rather than reapplying the PCIe unlock or changing firmware each turn. The model remains loaded; the previous dual-GPU Whisper demonstration remains a historical result, while this new test used the manual-only Whisper startup policy.

**What is not solved yet:** the eight logged model turns include four normal completions and four output-length terminations (three with no visible answer). The current priming evidence therefore does not establish reliable conversation completion, a guaranteed clock boost, continuous Gen2, faster end-to-end speech, or a filled 32K recall benchmark. A later serving-session snapshot also included two Gen1 x4 observations. We are publishing the negative results alongside the positive ones so independent researchers can reproduce the failure, not just the headline.

## Potential first documented integration

We may be among the first to document this particular combination of a low-cost P102-100 Windows gaming and Godot workstation, 27B ternary inference with configured 32K context, physical two-endpoint PCIe measurements, guarded restart recovery, and automatic per-conversation CUDA integrity checks. Global priority is unverified. The underlying unlock, model and runtime belong to their respective upstream projects; our contribution is integration, measurement and reproducible failure analysis.

## Replication challenge

Use the [version-pinned configuration](queen-windows-ai.md) and [reboot evidence](reboot-status.md), preserve a known-good recovery path and security protections, and do not retrain the link during an active workload. Compare identical prompts, identical conversation history and identical model settings, with and without the bounded checks. Record prompt evaluation separately from decoding, both PCIe ends, temperature, core clocks, numerical integrity, finish reasons and time to first meaningful response. A short answer benchmark is not equivalent to a long-context conversation test.

**Can you reproduce the result, find the cause of the low-clock phase, or point to an earlier documented equivalent?** [Join the open replication challenge](https://github.com/Timmywaddell/colten-steele-studios-mining-card-unlock/issues/1). We welcome corrections and failed replications, as well as successful ones.

All prices are approximate historical USD expenditure, including reused/free components; not replacement-market pricing. No new overclock, universal installer, proprietary binaries or private conversation content is published.

Credits: [KODAMA Technology](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER), [PrismML](https://github.com/PrismML-Eng/Bonsai-demo), [llama.cpp](https://github.com/ggml-org/llama.cpp), [whisper.cpp](https://github.com/ggml-org/whisper.cpp) and [DXVK](https://github.com/doitsujin/dxvk).

[Project home](../README.md) · [Original Queen benchmark](queen-windows-ai.md) · [Event CSV](../data/queen-turn-priming-20261129.csv)
