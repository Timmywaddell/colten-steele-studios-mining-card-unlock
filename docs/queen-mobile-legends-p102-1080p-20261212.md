# NVIDIA P102-100 Mobile Legends at 1080p: BlueStacks 5 setup on Windows

**Mobile Legends: Bang Bang is running online at a 1920 × 1080 display resolution on Project Queen, with the NVIDIA P102-100 rendering and physical PCIe Gen 2 ×4 verified at both ends of the connection.** We reused Queen’s working mining-GPU driver, Gen 2 initialization, display adapter and cooling setup.

**Recorded 12 December 2026 (Thailand), 11 December UTC.** [Project home](../README.md) · [P102 Windows foundation](../cards/p102-100.md) · [Dino’s Linux Gen 2 result](../linux/p102-gen2/README.md) · [Public measurement record](../data/queen-mobile-legends-20261212.json)

## Tested PC and working settings

| Component or setting | Recorded value |
|---|---|
| CPU / motherboard | Intel Core i3-9100F / ASRock B365 Pro4 |
| System RAM | 24 GB; separate from the allocation below |
| Render GPU | NVIDIA P102-100, approximately 10 GB VRAM |
| Display GPU | NVIDIA GeForce GT 1030 |
| OS / GPU driver | Windows 10 Pro 22H2, build 19045 / NVIDIA 582.78 |
| Physical PCIe link | **5.0 GT/s ×4** at the GPU and upstream port |
| Android runtime | **BlueStacks 5.22.166.1003, Pie64** |
| Game | Google Play `com.mobile.legends`, version 2.2.23.12351 |
| Display resolution / density | **1920 × 1080 / 240 DPI** |
| CPU / memory allocation | **4 cores / 12,288 MB** |
| Performance mode | **High Performance** |
| Graphics renderer setting | **Vulkan & OpenGL** (`vlcn`) |
| Frame controls | High frame rate on; **100 FPS cap**; VSync off |
| FPS counter / key labels | Counter enabled; key labels hidden |

The player log identified `NVIDIA P102-100/PCIe/SSE2` as its GL renderer. A final live sample showed the P102 at **45°C**, **100% fan**, a **250 W configured limit**, and **81.42 W actual draw**. These are observed operating conditions for this card, not instructions to apply its power limit to different hardware.

## What the FPS readings mean

Two menu spot samples showed **90 FPS in the lobby** and **41 FPS in a skin-selection screen**. The game had also been downloading additional resources. These samples establish working rendering and a visible frame counter; they are not an in-match average. The **100 FPS cap is a setting**, recorded separately from those observations.

The initial player allocation was two CPU cores. A 12-second sample consumed about two cores while the P102 used 21–39%, so CPU allocation was a reasonable optimization target. The user selected the four-core, High Performance, 12 GB and 100 FPS configuration above. Different scenes, resolution and frame limits prevent a causal before/after FPS percentage from these samples.

## Replication guide

### 1. Establish the existing P102 Windows foundation

Follow the [P102 Windows dual-GPU guide](../cards/p102-100.md#reproduce-the-windows-dual-gpu-approach). The monitor is attached to the GT 1030; the P102 supplies rendering. Confirm the physical card, a working Vulkan/graphics path, and fresh negotiated Gen 2 ×4 readings at both PCIe ends before changing game settings. An adapted Windows device name alone is insufficient identity evidence.

This game setup reuses that foundation. It does not require copying GTA V’s game-local DXVK files into BlueStacks. Let a shared AI finish its current work and release its resources through its normal workload controls.

### 2. Install BlueStacks Pie64

Download BlueStacks from its [official installer page](https://support.bluestacks.com/hc/en-us/articles/4402611273485-BlueStacks-5-offline-installer). The recorded offline installer was `BlueStacksFullInstaller_5.22.166.1003_amd64_native.exe`; its Authenticode signature was valid for Now.gg.

For that exact filename, the documented Pie64 selection is:

```bat
BlueStacksFullInstaller_5.22.166.1003_amd64_native.exe --defaultImageName Pie64 --imageToLaunch Pie64
```

Alternatively, use **Multi-instance Manager → Instance → Fresh instance → Pie 64-bit**. See the [Pie64 guide](https://support.bluestacks.com/hc/en-us/articles/4406032772877-How-to-use-Pie-64-bit-on-BlueStacks-5). Match the downloaded filename if the vendor changes its current build.

Recorded installer SHA-256:

```text
DBE8B99D3D06F520865D7ADD1C8651B4841D55BEF07FB04C9F2D025263ADCAB7
```

### 3. Install the official game

Open **System apps → Play Store**, sign in to your own Google account, and install **Mobile Legends: Bang Bang**. The tested package is `com.mobile.legends`. Complete the game’s normal login/tutorial and allow its resource downloads to finish before collecting comparison measurements. [Official app-installation instructions](https://support.bluestacks.com/hc/en-us/articles/360057712191-How-to-install-an-app-from-the-BlueStacks-Store-Play-Store-or-using-an-APK-on-BlueStacks-5).

### 4. Apply the recorded performance and picture settings

Open BlueStacks Settings; this installation uses **Ctrl + Shift + I**. In **Performance**, choose four cores, High Performance, the recorded memory allocation, high frame rate and the 100 FPS limit. Enable **Display FPS during gameplay**. In **Display**, select 1920 × 1080 and 240 DPI. In **Graphics**, retain **Vulkan & OpenGL** and the working P102 selection. Save and allow **BlueStacks** to restart, then confirm the saved values.

The 12 GB allocation was tested on a 24 GB host. It is not a minimum RAM requirement for Mobile Legends; use an allocation that leaves your own host usable. Fullscreen alone does not change a 1600 × 900 Android framebuffer into 1920 × 1080.

References: [resolution controls](https://support.bluestacks.com/hc/en-us/articles/4402958247949-How-to-change-screen-resolution-on-BlueStacks-5), [FPS controls](https://support.bluestacks.com/hc/en-us/articles/360058986331-Customize-FPS-on-BlueStacks-5), [graphics settings and player restart](https://support.bluestacks.com/hc/en-us/articles/360057389932-How-to-change-the-graphics-settings-on-BlueStacks-5).

### 5. Verify that the P102 is rendering

Check **Settings → Graphics → GPU in use**, then cross-check the player log and P102 utilization during the game. The Windows driver can expose an adapted friendly name, so use the established device identity. On the tested installation, the standard player log contained:

```text
GL_RENDERER = NVIDIA P102-100/PCIe/SSE2
GL_VERSION = OpenGL ES 3.0 (4.5.0 NVIDIA 582.78)
```

For the standard installation layout, the log is under `%ProgramData%\BlueStacks_nxt\Logs\Player.log`. If the wrong adapter is selected, use the [vendor’s GPU-selection instructions](https://support.bluestacks.com/hc/en-us/articles/360054877891-How-to-use-GPU-settings-to-increase-gaming-performance-on-BlueStacks-5) and verify the result again. Confirm the negotiated link through the existing P102 status/readback method; capability advertising is a separate field.

### 6. Check controls and measure a repeatable scene

**Shift + Tab** toggles the control labels on this installed version while leaving keyboard/mouse controls enabled. Use the player’s shortcut settings if another version assigns a different key. **F11** toggles fullscreen.

Enter a training/custom match, record its duration, graphics preset, scene, resolution and FPS, and repeat the same scene when comparing settings. Record network latency separately from frame rate. Keep the AI paused for the comparison and record GPU temperature and actual link speed alongside the game result.

## Automatic AI/game resource sharing

Queen’s existing workload controller now recognizes the full BlueStacks player lifetime. The guarded Mobile Legends desktop shortcut releases AI resources through that controller and saves the prior AI return state. Closing only the game inside a still-running player does not release ownership; closing the player does. Hold/manual-off is preserved, while a normal AI session follows the existing return policy.

Deployment retained the running game and cooling and left no Smart/Fast model engine competing with the player. The integration passed its existing scheduler fixtures, **85 isolated Node tests** and **34 added Windows policy, SQLite, mutex and boot-identity checks**. This is Queen’s custom integration, not a downloadable universal AI scheduler. Its complete running-AI → game → AI return cycle is the one remaining live acceptance check for this update.

## Related results

- [P102 Linux Gen 2 ×4: the lead Dino milestone](../linux/p102-gen2/README.md)
- [Dino Bonsai 2.5 native-MTP optimization](../linux/bonsai-2.5-mtp/README.md)
- [Earlier Queen Windows gaming and Gen 2 results](../cards/p102-100.md)

Credit for the Windows P102 Gen 2 foundation remains with [KODAMA Technology](https://github.com/KODAMA-TECHNOLOGY/P102-PCIE2.0ULOCKER). BlueStacks supplies the Android runtime; MOONTON supplies Mobile Legends. Colten Steele Studios performed this configuration, integration and verification.
