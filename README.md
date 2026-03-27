# NAM to ToneX Converter

> **Conversion direction:** `.nam` → ToneX preset.
> The repository is named `tonex-to-nam` after the project it was seeded from; the application itself converts **NAM models into ToneX presets**.

A cross-platform C++ desktop application that loads a **Neural Amp Modeler (.nam)** file, plays audio through the model, and automates the **IK Multimedia ToneX** standalone application to capture and train a ToneX preset — all without any manual steps.

---

## Architecture

The project is built on four pillars:

| Pillar | Technology | Role |
|---|---|---|
| **NAM DSP** | [NeuralAmpModelerCore](https://github.com/sdatkinson/NeuralAmpModelerCore) | Loads `.nam` files and processes audio through the neural network model |
| **GUI & Audio** | [JUCE 7](https://github.com/juce-framework/JUCE) | Cross-platform window, audio device management, audio callback pipeline |
| **Virtual Audio Driver** | VB-Audio Cable (Windows) / BlackHole or Loopback (macOS) | Creates a loopback path so processed audio from this app reaches ToneX as its input |
| **OS Automation** | `SendInput` / Win32 (Windows) · `CGEvent` / CoreGraphics (macOS) | Simulates mouse clicks inside the ToneX UI to trigger Capture and Train |

### Component diagram

```
┌──────────────────────────────────────────┐
│            NamToTonex (this app)         │
│                                          │
│  ┌─────────────┐    ┌──────────────────┐ │
│  │ NamProcessor│───▶│  AudioEngine     │ │
│  │ (NAM DSP)   │    │ (JUCE DeviceMgr) │ │
│  └─────────────┘    └────────┬─────────┘ │
│                              │           │
│  ┌─────────────┐             │           │
│  │ToneXAutomator│            │           │
│  │(OS UI ctrl) │             │           │
│  └─────────────┘             │           │
└──────────────────────────────┼───────────┘
                               │ virtual audio device
                    ┌──────────▼──────────┐
                    │  ToneX Standalone   │
                    └─────────────────────┘
```

---

## Prerequisites

| Requirement | Minimum version | Notes |
|---|---|---|
| CMake | 3.22 | `cmake --version` |
| C++ compiler | C++17 | MSVC 2019+, Clang 12+, or GCC 11+ |
| Git | any recent | Required by FetchContent |
| **Windows** JUCE dependencies | — | Visual Studio Build Tools with Windows SDK |
| **macOS** JUCE dependencies | Xcode 13+ | Xcode Command Line Tools, macOS 11+ SDK |
| Virtual audio driver | — | [VB-Audio Cable](https://vb-audio.com/Cable/) (Windows) or [BlackHole](https://existential.audio/blackhole/) (macOS) |
| ToneX standalone | 1.x | Must be installed for Phase 2/3 automation |

> **Note:** JUCE and NeuralAmpModelerCore are downloaded automatically by CMake via `FetchContent`. You do **not** need to clone them manually.

---

## Building

```bash
# 1. Clone this repository
git clone https://github.com/johnborillo/tonex-to-nam.git
cd tonex-to-nam

# 2. Configure (Release build)
cmake -B build -DCMAKE_BUILD_TYPE=Release

# 3. Build
cmake --build build --config Release

# 4. (Optional) Run tests
cd build && ctest --output-on-failure
```

The compiled application will be at:

- **macOS:** `build/NamToTonex_artefacts/Release/NamToTonex.app`
- **Windows:** `build\NamToTonex_artefacts\Release\NamToTonex.exe`

---

## Usage

1. **Install a virtual audio driver** (VB-Audio Cable / BlackHole) and configure it as the system default output — or select it inside ToneX as its audio input.
2. **Launch ToneX standalone** and open a new capture session.
3. **Launch NAM to ToneX Converter.**
4. Click **Load .nam File** and select your `.nam` model.
5. Click **Start Capture** — the app will:
   - Start routing audio processed by the NAM model to the virtual device.
   - Automate ToneX's Capture and Train buttons.
6. Wait for ToneX to finish training. Your new ToneX preset is ready.

---

## Phase Roadmap

### Phase 1 — NAM Host *(current)*
- [x] Load `.nam` file with NeuralAmpModelerCore
- [x] Real-time audio processing via JUCE `AudioAppComponent`
- [x] Basic GUI (Load button, status label, Start Capture button)
- [x] `AudioEngine` wrapper for device enumeration and selection
- [x] `ToneXAutomator` stubs with platform guards

### Phase 2 — Loopback Proof of Concept
- [ ] Integrate virtual audio driver detection (VB-Audio / BlackHole)
- [ ] Route processed NAM audio to the virtual output device
- [ ] Verify ToneX receives the processed signal as its capture input
- [ ] Add audio level metering to the GUI

### Phase 3 — Virtual Driver & Full Automation
- [ ] Map ToneX UI button coordinates for Capture and Train
- [ ] Implement reliable capture-complete detection (audio silence / timeout)
- [ ] End-to-end single-click workflow
- [ ] Preset naming and export
- [ ] Batch conversion (multiple `.nam` files → multiple ToneX presets)

---

## Project Structure

```
tonex-to-nam/
├── CMakeLists.txt          # Top-level build configuration
├── src/
│   ├── CMakeLists.txt      # Source file registration
│   ├── Main.cpp            # JUCE application entry point
│   ├── MainComponent.h/.cpp  # Main window UI + audio callbacks
│   ├── NamProcessor.h/.cpp   # NAM DSP wrapper
│   ├── AudioEngine.h/.cpp    # Audio device management
│   └── ToneXAutomator.h/.cpp # OS-level UI automation
└── tests/
    ├── CMakeLists.txt        # GoogleTest setup
    └── NamProcessorTest.cpp  # Unit tests
```

---

## License

MIT — see [LICENSE](LICENSE) for details.
