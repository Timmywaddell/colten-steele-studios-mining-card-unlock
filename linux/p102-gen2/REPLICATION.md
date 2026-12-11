# P102-100 Linux Gen 2 ×4: replication and verification guide

This guide helps you **identify the P102, verify the physical link, inspect the exact final correction source, and reproduce the measurement conditions** behind Project Dino's first stable and usable Linux Gen 2 result. The measured activation used the same-session preparation described in [Observed sequence](OBSERVED-SEQUENCE.md); this release does not supply a complete clean-boot installer.

## 1. Check the card and physical link

The supplied status tool needs Linux, Python 3 and `setpci` from `pciutils` for complete raw-status checks. It reads sysfs and PCIe Link Status, identifies the P102's direct upstream device, and writes JSON to standard output. It does not change registers, reload drivers, start CUDA, or launch a game.

From the repository root:

```bash
cd linux/p102-gen2
python3 tools/read-pcie-link.py
```

If PCI configuration access is restricted, use the same read-only command with the privileges needed to read it:

```bash
sudo python3 tools/read-pcie-link.py
```

If more than one P102 is installed, specify the full address shown by `lspci -Dnn`. The recorded machine used the address below; verify yours rather than assuming it matches:

```bash
lspci -Dnn -d 10de:1b07
sudo python3 tools/read-pcie-link.py --gpu 0000:01:00.0
```

An accepted observation has all of the following:

| Field | Required result for this milestone |
|---|---|
| GPU identity | NVIDIA P102-100, `10de:1b07` |
| GPU and upstream sysfs speed | `5.0 GT/s PCIe` |
| GPU and upstream sysfs width | `4` |
| Raw status speed code | `2` at both ends |
| Raw status width | `4` at both ends |
| Link Training | Clear at both ends |
| Tool result | `paired_gen2_x4_nontraining: true` |

The historical raw word was `0x1042` at both ends. The reader decodes the speed, width and training fields, allowing other independent status bits to differ. A raw `0x1041` represents Gen 1 ×4. An advertised capability or requested target alone is not the negotiated link speed.

The tool exits `0` only if every observed pair meets its Gen 2 ×4/nontraining check. Exit `2` means a check failed or raw status could not be read; inspect the JSON instead of treating an unavailable reading as a pass.

If the link is already at Gen 2 ×4, preserve that state and move to measurement. The correction utility is not needed to inspect an already-working connection.

## 2. Record the environment and workload conditions

Record the kernel, driver, GPU clocks and cooling alongside the link observations:

```bash
uname -r
nvidia-smi --query-gpu=name,pci.bus_id,driver_version,pstate,temperature.gpu,fan.speed,power.limit,clocks.gr,clocks.mem --format=csv
```

Match the [tested hardware/software table](README.md#tested-hardware-and-software) when reproducing the original experiment. The final correction's source intentionally requires the recorded P102 and Intel direct-upstream identities and exact initialization fields. Changing those checks creates a new candidate with different qualification requirements.

The original attended run used valid cooling telemetry, a 250 W power limit and an 80°C stop threshold. Recorded fan target and speed were 100%. It admitted the activation only while the GPU was idle and no compute application was present. Keep a functioning cooling monitor through any driver work; the source utility itself is not a fan controller or thermal supervisor.

## 3. Inspect and build the exact final correction

The [focused C source](research/p102-post-init-once-20261210.c) is the original project-owned file, byte-for-byte. Verify its published SHA-256 before compiling:

```bash
sha256sum research/p102-post-init-once-20261210.c
```

Expected source hash:

```text
d824f471d8f3f0099087af1f6cccf221ebb8faa567ebcb4b83945c01e4c14d96
```

Build it with a Linux C compiler:

```bash
cc -std=c11 -O2 -Wall -Wextra \
  research/p102-post-init-once-20261210.c \
  -o p102-post-init-once
```

This command builds the source; it does not activate anything. A fresh build is not expected to share the recorded executable hash across different compiler environments.

### Read-only admission inspection

The utility's default mode checks the **pre-correction Gen 1 state**, rather than serving as a general status display:

```bash
sudo ./p102-post-init-once
```

It creates/uses its operator lock file but makes no GPU-register or PCIe-control writes in this mode. A candidate matching the historical prerequisites prints `ADMISSION_PASS` and `READ_ONLY_COMPLETE_NO_HARDWARE_WRITES`. An already-working Gen 2 connection will not match its required stationary Gen 1 admission state; use the status reader in section 1 for that case.

Before the measured activation, the attended wrapper also checked its session identity, stock and candidate module hashes, the disabled early parameter, the exact driver-policy string, cooling telemetry, and idle workload ownership. Those controls are part of the [recorded sequence](OBSERVED-SEQUENCE.md), not replaced by successfully compiling this small utility.

### The recorded apply entry point

The exact explicit entry point used by that attended wrapper was:

```text
p102-post-init-once --apply-post-rm-once
```

Use it only inside a separately reviewed, attended reproduction that establishes the documented prerequisites. It requires a protected root-owned `/var/lib/dino-gen2` evidence directory and retains a persistent one-attempt latch. It will refuse a different GPU, port, topology, capability, target speed, current link state or register pattern. Do not remove guards or clear the latch to force another attempt.

The utility changes one masked field, verifies its readback, then requests at most one upstream retrain. Its success output is **provisional until the loaded validation passes**. The earlier same-boot initialization state is essential context: copying the final policy keys or apply command onto a clean stock boot has not been qualified as a complete reproduction procedure.

## 4. Reproduce the measurements

Start a link-observation log in one terminal while performing your controlled workload validation in another:

```bash
sudo python3 tools/read-pcie-link.py --gpu 0000:01:00.0 \
  --seconds 120 --interval 0.5 > p102-link-observations.jsonl
```

This command samples the link only. It does not establish that a CUDA workload was active; record workload start/end timestamps alongside its output.

The historical validator alternated these two project programs for at least 120 seconds:

| Check | Historical measurement definition |
|---|---|
| Native computation | Native `sm_61` kernel; 8,192 exact values checked |
| CUDA library computation | CUDA 12.9 cuBLAS SGEMM numerical-correctness check |
| Host/device transfers | Page-locked host memory; 1, 8 and 32 MiB; H2D and D2H |
| Timing repetitions | Five per size/direction, with median/minimum/maximum reported |
| Transfer integrity | Round-trip comparison before each timed series |
| Continued acceptance | Valid telemetry, temperature below 80°C, 250 W limit, paired Gen 2 ×4 and no training |

It completed **94 computation programs and 93 transfer programs**. The existing historical executables were named `dino-sm61-cublas-smoke` and `dino-gen2-workload-20261121`; they are preserved with the original evidence but are not distributed in this source release. The public [sanitized result JSON](data/cuda-validation-20261210.json), [CSV](../../data/dino-p102-linux-gen2-20261210.csv), and [dated report](../../docs/dino-p102-linux-gen2-20261210.md) define the reference measurement. An independent benchmark should identify its own source/version and be reported as an independent measurement.

For a comparable Gen 1/Gen 2 experiment, keep the same benchmark executable, transfer sizes, pinned-memory mode, repetition count and measurement method. Report both physical endpoints and computation correctness with the throughput. Do not change a working device back to Gen 1 simply to produce a baseline; use an appropriately prepared independent test session.

Compare **decimal GB/s** with decimal GB/s. The reference 32 MiB result is the median of 93 per-run medians: **1.5508 H2D / 1.6740 D2H**. It is PCIe bandwidth; it is not a measured FPS or language-model speed multiplier.

## 5. Preserve and report a successful result

Retain the hardware/software versions, source and binary hashes, starting state, both endpoint readings, workload logs, temperature/fan/power observations, and kernel errors. Separate missing counters from zero counters; root-port AER counters were unavailable in the original result.

A concise replication report should include:

- GPU and upstream PCI IDs, topology, kernel, driver and CUDA version.
- The exact initialization sequence and its starting state.
- Both physical links during the workload, plus numerical correctness and transfer methodology.
- Cooling observations and new Xid/AER errors in the captured interval.
- Whether the result belongs to the same boot or has also been demonstrated after an independently recorded warm/cold boot.

Once Gen 2 is working, observe it rather than automatically repeating writes. A reboot, driver reload or power cycle can remove volatile state; the original stock driver on disk is a separate recovery baseline. The project records the measured success and continues clean-boot/recovery qualification separately.
