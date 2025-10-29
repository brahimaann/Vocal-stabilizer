# Vocal Stabilizer — Starter Kit

Bite‑sized roadmap and two-track implementation:

- **Track A (Prototype - Python/PySide6):** Quick window + live spectrum analyzer to validate UX, overlays, and cheat‑sheet flow.
- **Track B (Production - JUCE/C++ VST3 + Standalone):** DAW‑ready audio plugin with beginner/pro modes, spectrum, compressor, de‑esser, and educational overlays.

This starter includes:
- `ROADMAP.md` — phased plan with acceptance criteria.
- `INITIAL.md` — local setup for Windows (VS2022 + CMake) and Python prototype.
- `CONTEXT.md` — goals, non‑goals, UX principles, naming, and code style.
- `plugin/` — JUCE CMake skeleton for a VST3 + Standalone with a minimal spectrum view.
- `prototypes/py-spectrum/` — PySide6 live spectrum prototype to iterate on UI/UX quickly.
- `resources/cheatsheet.json` — sample educational overlay content.

> Start with **Track A** to verify the UX/overlay. In parallel or next, build **Track B** to get a loadable VST3 + Standalone app.
