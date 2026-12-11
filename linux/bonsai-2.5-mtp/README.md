# Dino: approximately 65 tokens/s with Bonsai 2.5 native MTP

[Project home](../../README.md) · [Lead milestone: P102 Linux Gen 2 ×4](../p102-gen2/README.md) · [Linux research area](../README.md)

**Dino’s Linux P102-100 produced 64.25 tokens/s of decode with Ternary Bonsai 2.5 27B, versus 21.38 tokens/s with native MTP disabled.** The same official MTP model and the same runtime were used on both sides: enabling the model’s draft head delivered a **3.01× decode improvement** on the recorded counting request. A subsequent clock-instrumented run reproduced **64.44 tokens/s**. This result belongs to **Dino**, independently of the Queen Windows gaming and AI configuration.

The headline describes the runtime’s average decode rate within a 160-output-token counting request at a 4,096-token context allocation, reasoning off, one warmup and one measured request per case and mode. The comparison ran in fixed order, MTP off then on. The 64.44 figure is the best retained instrumented repetition, rather than an average across tasks or repeated trials. The raw fields and the other tasks are retained in [the benchmark data](./bonsai-benchmark-data.json).

## What made the difference

The measured software change was **native multi-token prediction** in the official `-mtp.gguf` model, enabled through PrismML’s `draft-mtp` implementation. The configured draft length was three tokens and the minimum draft probability was 0.1. For the counting request, **118 of 120 proposed draft tokens were accepted: 98.33%**. The server log independently reports speculative decoding enabled and a mean accepted sequence length of 3.95.

Both sides already ran with the GPU and upstream PCIe link at **5.0 GT/s ×4**. The threefold comparison therefore measures the MTP setting on that working platform; it does not isolate a Gen 1 versus Gen 2 effect. The benchmark did not change the driver, PCIe configuration, clock settings, or cooling policy.

## The measured result

| Measure | Native MTP off | Native MTP on |
|---|---:|---:|
| Returned output tokens | 160 | 160 |
| Runtime-reported decode | 21.378565 tokens/s | **64.250420 tokens/s** |
| Decode timing field | 7,437.356 ms | 2,474.692 ms |
| Prompt tokens | 36 | 36 |
| Prompt processing | 41.800486 tokens/s | 40.111108 tokens/s |
| Prompt timing | 861.234 ms | 897.507 ms |
| Supervisory request wall time | 8.699452 s | **4.094234 s** |
| Draft tokens accepted/generated | — | **118 / 120** |
| Completion reason | Output limit | Output limit |

The runtime’s decode formula here is `(predicted_n - 1) / (predicted_ms / 1000)`: **159 decode intervals / 2.474692 seconds = 64.250420 tokens/s**, with 160 output tokens returned. The first token is accounted for differently from the following decode intervals. The measured wall time includes prompt processing, the API request, and the supervisor’s monitoring cadence. It improved by **2.12×**, separately from the 3.01× decode ratio. Streaming was disabled, so this experiment did not measure time to first token.

The other two requests show why the workload matters:

| Task | Output tokens | MTP off → on decode | Supervisory wall time | Result |
|---|---:|---:|---:|---|
| Counting | 160 | 21.38 → 64.25 tokens/s | 8.699 → 4.094 s | Identical text; both stopped at the output cap |
| Python square function | 11 | 20.91 → 54.32 tokens/s | 2.051 → 1.546 s | Identical correct simple function |
| Arithmetic | 4 | 20.97 → 24.43 tokens/s | 1.535 → 1.543 s | Identical answer `120`; expected `72` |

## Exact model and runtime

| Component | Recorded value |
|---|---|
| GPU | NVIDIA P102-100, Pascal SM 6.1, 10 GiB VRAM |
| Host | Dino Linux; 12 GB installed system RAM |
| Driver / kernel | NVIDIA 580.196.07 / Linux 7.0.0-31-generic |
| Runtime | PrismML llama.cpp, **prism-b12178-03ec600**, official Linux x64 CUDA 12.4 package |
| Source commit | `03ec60072cdd32a03ae931969af62e57bfb0c8dc` |
| Model | `Ternary-Bonsai-2.5-27B-PTQ1_0-mtp.gguf` |
| Model bytes | 6,232,818,944 |
| Context / parallel slots | 4,096 / 1 |
| GPU layers / CPU threads | 99 / 3 |
| Batch / microbatch | 128 / 128 |
| K / V cache | f16 / f16 |
| Reasoning | Off |
| Native speculation | `draft-mtp`, maximum draft 3, minimum probability 0.1 |
| Request settings | Temperature 0; seed 73; maximum 160 output tokens; prompt cache off; streaming off |

This was a **prebuilt-release test**. The reproduction target is the recorded binary and its libraries; no unrecorded local CMake options or newer kernels are assumed. The server log reports MTP chaining off.

Authoritative upstream sources:

- [PrismML runtime repository](https://github.com/PrismML-Eng/llama.cpp)
- [Exact release](https://github.com/PrismML-Eng/llama.cpp/releases/tag/prism-b12178-03ec600)
- [Exact source commit](https://github.com/PrismML-Eng/llama.cpp/commit/03ec60072cdd32a03ae931969af62e57bfb0c8dc)
- [Official model repository](https://huggingface.co/prism-ml/Ternary-Bonsai-2.5-27B-GGUF)
- [Exact model file and publisher SHA-256](https://huggingface.co/prism-ml/Ternary-Bonsai-2.5-27B-GGUF/blob/main/Ternary-Bonsai-2.5-27B-PTQ1_0-mtp.gguf)

### Artifact checksums

```text
626dc154204531df146a428d455b53c64534b8f022e98cb0760881b48a35557e  runtime archive
89e7f20b23b97bf77b91a0143a168763f7835fd6e0a7a7a23bb70951d991c02c  llama-server
e0fc5f3d47b9c926d52677d303b19df356a2376614b3e1cb9973865fc04ca431  Ternary-Bonsai-2.5-27B-PTQ1_0-mtp.gguf
```

The preserved runtime archive was read back against its extracted manifest: all 88 expected entries matched, with no missing or mismatched entry.

## Reproduce the recorded software profile

These commands identify the exact published upstream artifacts and transcribe the launch settings from the project’s archived `dino-mtp-ab-20261211.py`. Local paths, key-file location, and the loopback bind address are parameters. Use a separate test directory and the machine’s existing workload admission and cooling arrangement; the command below is a runtime profile, not a replacement for that supervisor.

### Obtain the pinned artifacts

Run in a new staging directory:

```bash
curl --fail --location --proto '=https' --proto-redir '=https' \
  --output prism-b12178-cuda124.tar.gz \
  'https://github.com/PrismML-Eng/llama.cpp/releases/download/prism-b12178-03ec600/llama-prism-b12178-03ec600-bin-linux-cuda-12.4-x64.tar.gz'

curl --fail --location --proto '=https' --proto-redir '=https' \
  --output Ternary-Bonsai-2.5-27B-PTQ1_0-mtp.gguf \
  'https://huggingface.co/prism-ml/Ternary-Bonsai-2.5-27B-GGUF/resolve/main/Ternary-Bonsai-2.5-27B-PTQ1_0-mtp.gguf'

sha256sum --check <<'SHA256'
626dc154204531df146a428d455b53c64534b8f022e98cb0760881b48a35557e  prism-b12178-cuda124.tar.gz
e0fc5f3d47b9c926d52677d303b19df356a2376614b3e1cb9973865fc04ca431  Ternary-Bonsai-2.5-27B-PTQ1_0-mtp.gguf
SHA256
```

Extract the verified runtime into that staging area. Set `BONSAI_RUNTIME` to the directory containing its `llama-server` and matching libraries, `BONSAI_MODEL` to the verified model, `BONSAI_KEY_FILE` to a newly generated temporary API-key file, and `BONSAI_BIND_HOST` to a loopback address. Check the extracted executable against the `llama-server` checksum above.

### Launch settings copied from the successful supervisor

```bash
: "${BONSAI_RUNTIME:?Set the verified runtime directory}"
: "${BONSAI_MODEL:?Set the verified MTP model path}"
: "${BONSAI_KEY_FILE:?Set the temporary private API-key file}"
: "${BONSAI_BIND_HOST:?Set a loopback bind address}"

LD_LIBRARY_PATH="$BONSAI_RUNTIME" \
"$BONSAI_RUNTIME/llama-server" \
  -m "$BONSAI_MODEL" \
  --host "$BONSAI_BIND_HOST" --port 8797 \
  --api-key-file "$BONSAI_KEY_FILE" \
  --no-ui --no-mmproj \
  -c 4096 -np 1 --no-context-shift \
  -ngl 99 -t 3 -b 128 -ub 128 \
  -ctk f16 -ctv f16 \
  --reasoning off \
  --spec-type draft-mtp \
  --spec-draft-n-max 3 --spec-draft-p-min 0.1
```

The matched baseline used **the same MTP model**, replaced `--spec-type draft-mtp` with `--spec-type none`, and omitted the two `--spec-draft-` arguments. Run the two servers sequentially.

After the authenticated health endpoint reports ready, the original supervisor first sent one warmup request to `/v1/chat/completions`:

```json
{
  "messages": [{"role": "user", "content": "Reply with exactly OK."}],
  "temperature": 0,
  "max_tokens": 8,
  "seed": 73,
  "stream": false,
  "cache_prompt": false
}
```

Its measured counting request was:

```json
{
  "messages": [{
    "role": "user",
    "content": "Return exactly the integers from 1 through 60, separated by one space. Do not include explanations or punctuation."
  }],
  "temperature": 0,
  "max_tokens": 160,
  "seed": 73,
  "stream": false,
  "cache_prompt": false
}
```

Preserve the response’s `usage`, `timings`, draft counts, and finish reason alongside wall time. The original synthetic prompts and responses are included in [the evidence data](./bonsai-benchmark-data.json). All three measured outputs matched between modes; that is an output-equivalence result, with correctness shown separately in the table.

## Clock state: an independent condition

A later instrumented repetition of the same 4K MTP counting profile recorded **64.435183 tokens/s** with loaded memory-clock samples at **5,508 MHz**. Another MTP-enabled run recorded **9.822296 tokens/s** while loaded samples remained at **405 MHz**, despite the same 118/120 draft acceptance. Those are separate clock-state observations, not the off/on baseline used for the threefold claim.

A bounded native CUDA warmup reached the faster state on the successful repetition, but subsequent attempts did not reliably reproduce that transition. Preserve the working driver/Gen 2/cooling state and inspect actual loaded clocks when diagnosing a slow run. The publication does not turn those intermittent warmups into an automatic recovery recipe.

During the original matched A/B, 139 active-child monitoring samples retained Gen 2 ×4 at both link endpoints; peak GPU temperature was 47°C and peak VRAM use was 7,226 MiB. The existing cooling controller and shared GPU workload lock remained in charge.

## Evidence provenance

- Matched A/B: `P102-BONSAI25-MTP-AB-GEN2-20261210T210911Z.tgz`, SHA-256 `a1abf57655bb61bf6c2dfa680d02007f3255431ae03478905e797274a2a902aa`.
- Source supervisor: `dino-mtp-ab-20261211.py`, SHA-256 `a41bf24d3a5cbbfb35296ded2ba2c6b7b642da41019919b01e6cc78f8168894b`.
- Clock diagnostics: `P102-MTP-CLOCK-DIAGNOSTICS-20261211.tgz`, SHA-256 `490523ee1c1da97441513b4592fd3717dde10ac76e26259d092398d176f9d7ab`.
- Public numeric transcription: [bonsai-benchmark-data.json](./bonsai-benchmark-data.json).

Archive basenames and checksums identify the retained originals. Private storage paths, connection details, process identities, boot identifiers, and credentials are omitted from this publication.

