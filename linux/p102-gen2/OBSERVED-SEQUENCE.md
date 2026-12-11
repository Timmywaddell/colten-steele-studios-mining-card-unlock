# How the P102 Linux Gen 2 ×4 result was achieved

The successful **10 December 2026** experiment combined a P102-specific driver candidate, initialization-state observations, one guarded field correction and one upstream retrain. This page records the sequence that actually ran, including intermediate outcomes, so independent work can preserve the relevant state instead of assuming that the final command is a clean-boot recipe.

## Successful final configuration

The accepted session used the corrected retention candidate with the early transaction disabled:

```text
dino_gp102_early=0
NVreg_RegistryDwords=RmForceEnableGen2=1;RMPcieLinkSpeed=0x1
```

The corresponding sysfs early parameter read `N`. The installed stock module on disk remained unchanged; the experimental module was loaded temporarily. The final successful module's SHA-256 was:

```text
d9b11b2e007d641990b2fb52c37422514e3a7f6885e6367ad58b1dd49c3dcc75
```

These parameter values record the accepted state. Their individual necessity was not isolated by the experiment.

## Recorded stages

| Stage | What was tested | Observed outcome |
|---|---|---|
| 1. Rollback correction | Accept a register already restored to its original value, then independently verify restoration | Corrected candidate built without modifying the original candidates |
| 2. Early-only transaction | Synchronous PCI-probe hook after BAR0 ownership and before private RM initialization | Both links briefly reached `0x1042`, then returned to `0x1041` after normal initialization |
| 3. Early plus retention | Retention candidate with the early transaction enabled | Early retrain acceptance failed; ten non-retrain rollback callbacks completed, while physical retrain was not certified reversible |
| 4. Policy configuration | Same corrected retention candidate, early transaction disabled, the two recorded policy keys enabled | CUDA correctness passed, but the physical link and transfer rate remained Gen 1 |
| 5. Post-initialization inspection | Compare the eight existing register masks with their intended values | Seven matched; the speed-control field at `0x8c040` differed |
| 6. Focused correction | Preserve unrelated bits in that field and request one upstream retrain | Five consecutive paired Gen 2 ×4 observations, followed by the successful 120-second CUDA validation |

## The decisive field observation

On the tested card, the full value at `0x8c040` was `0x20585800`. Under mask `0x000c0000`, its field was `0x00080000` instead of the intended `0x00040000`. A single guarded 32-bit operation produced `0x20545800`. Bits outside the mask were preserved.

The upstream Link Control observation then changed from `0x0c40` to `0x0c60`, requesting retraining while preserving the other bits. These full words are **observations from this configuration**, not portable values to write on arbitrary hardware.

The final utility checks the following exact recipe masks before proceeding:

| Register | Mask | Required masked value |
|---|---:|---:|
| `0x8872c` | `0x0000000f` | `0x00000006` |
| `0x2241c` | `0x00000081` | `0x00000081` |
| `0x8841c` | `0x00006000` | `0x00000000` |
| `0x8c2c0` | `0x00000004` | `0x00000000` |
| `0x8c300` | `0x00000010` | `0x00000000` |
| `0x8c040` | `0x000c0000` | Target `0x00040000`; the corrector requires the exact recorded prior word |
| `0x8c1c0` | `0x000f0000` | `0x00020000` |
| `0x88610` | `0x00001001` | `0x00000001` |

The source also verifies the P102 and Intel port identities, direct parent relationship, PCIe capability chain, Gen 2 capability and target speed, stationary Gen 1 ×4, register validity, and width/commit bits. An operator lock and durable one-attempt latch are retained. The lock does not serialize NVIDIA's internal power-management activity; the successful operation was attended and performed while the GPU was idle.

After a retrain or observed link transition, the utility neither retries automatically nor claims a reversible restoration. Its initial success message is deliberately `PROVISIONAL_GEN2_X4 CUDA_UNVERIFIED`; the separate loaded validation establishes the published result.

## Source and binary identities

| Artifact | SHA-256 |
|---|---|
| Original installed NVIDIA module | `be1ad4688523bd8a3cd17e9f0ddbfa806acebaf70b2818b3378b498704f7292c` |
| Corrected early-only candidate | `67161490fae40952fac9b18c162a49b3d74270426982f7e964d13204e4d09f74` |
| Corrected retention candidate used in accepted state | `d9b11b2e007d641990b2fb52c37422514e3a7f6885e6367ad58b1dd49c3dcc75` |
| Published focused-correction source, exact original bytes | `d824f471d8f3f0099087af1f6cccf221ebb8faa567ebcb4b83945c01e4c14d96` |
| Executed focused-correction binary in the measured run | `6de765fb2fbd0c9d78b09952bf9b827a2da5f6ceadbc70edb94dc07d2c72d475` |
| Historical CUDA-validation supervisor | `ef0c28158f9c267b0c703c6433802ff5ea63f82d26d299d8bb4107b20014c41b` |
| Original final analysis JSON | `a8396f73c7ab24c13d7f5030c7a21e49da53a36cc269ecb20ed43de1171bbb1f` |
| Preserved original evidence archive | `a6d9c1bdc581c4da7ef35ca0824e8e97bdcbfad8cd8c7429418f2d99a059c2af` |

Module `srcversion` was identical across two different candidates; it was not used as a unique binary identity. The hashes above preserve provenance. A new compilation can produce a different executable hash, and the proprietary module hashes are evidence identities rather than download links.

## Build record

The accepted retention candidate was built using the matching kernel headers and the existing NVIDIA driver build system:

```text
make -C <reviewed-candidate-source-tree> \
  NV_KERNEL_MODULES=nvidia \
  SYSSRC=/lib/modules/7.0.0-31-generic/build \
  SYSOUT=/lib/modules/7.0.0-31-generic/build \
  -j2 modules
```

This is the recorded build invocation with the private staging path replaced by a descriptive placeholder. It is not sufficient by itself to reconstruct the candidate: the matching source changes and retention input are also required. No NVIDIA kernel object or proprietary driver binary is redistributed here.

Continue with the [replication and verification guide](REPLICATION.md).
