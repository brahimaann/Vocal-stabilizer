# CONTEXT

## Goal
Ship a **beginner‑friendly vocal processing plugin** with **educational overlays**. Two modes:
- **Beginner:** Input, Compress, De‑Ess, Output.
- **Pro:** Adds HPF, ratio/attack/release, sibilant band, lookahead* (stretch goal).

## Non‑Goals (v1)
- No multi‑band comp, no pitch correction, no convolution reverb.
- No macOS/AU until Windows/VST3 is stable.

## UX Principles
- `?` toggles overlay with bite‑sized diagrams + “try this” recipes.
- Tooltips are **short, prescriptive**, and mode‑aware.
- UI at 60fps when idle; spectrum at 30–60fps with throttling.
- Accessible: keyboard focus, high‑contrast theme option.

## Tech Choices
- **Prototype:** PySide6 + sounddevice + numpy + pyqtgraph → fast iteration.
- **Plugin:** JUCE (C++17) + CMake + VST3 + Standalone.
- FFT: JUCE `dsp::FFT` (Hann/Blackman‑Harris).

## Code Style
- C++: clang-format (LLVM style), `.editorconfig` enforced.
- Parameters via `AudioProcessorValueTreeState`. Named for DAW automation.

## Files of Interest
- `resources/cheatsheet.json` — One‑liners, diagrams refs, recipes per mode.
- `prototypes/py-spectrum/main.py` — Live spectrum + overlay.
- `plugin/src/SpectrumAnalyser.*` — FFT + draw path.
