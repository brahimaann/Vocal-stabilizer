# ROADMAP (Bite‑Sized)

## Phase 0 — Tooling & Repo (0.5–1 day)
- [ ] Create repo, enable GitHub Actions CI for CMake build (Windows).
- [ ] Add `.editorconfig`, clang-format, pre-commit hooks.
- [ ] Confirm VS2022 + CMake builds run locally.
**Accept:** `cmake --build` produces Standalone app target (even if UI is placeholder).

## Phase 1 — Track A: Python Prototype (1–2 days)
- [ ] Launch PySide6 window with a toolbar: `?` (overlay), Mode: Beginner/Pro.
- [ ] Live mic capture (sounddevice) + FFT (NumPy) + spectrum plot (pyqtgraph).
- [ ] Load `cheatsheet.json` and show hover tooltips + panel overlay.
**Accept:** Spectrum updates in real time; overlay toggles via `?`; mode switch gates controls.

## Phase 2 — JUCE Skeleton (1 day)
- [ ] Build VST3 + Standalone with JUCE via CMake FetchContent.
- [ ] Basic AudioProcessor + Editor; draw level meter & placeholder spectrum grid.
- [ ] Wire keyboard `?` and on‑screen button for overlay panel (static content from JSON).
**Accept:** Plugin loads in a DAW, Standalone runs; UI toggles overlay pane.

## Phase 3 — Spectrum Analyzer (1–2 days)
- [ ] Implement ring buffer + windowed FFT (dsp::FFT, Blackman‑Harris).
- [ ] Draw magnitude curve + peak hold + simple smoothing.
- [ ] FPS limiter for UI (~30–60 Hz repaint).
**Accept:** Clean, stable spectrum in both Standalone and VST3 in DAW.

## Phase 4 — Signal Path: Input Gain + Output Metering (0.5 day)
- [ ] Add input trim, output gain; true peak/RMS meters.
- [ ] Preset: “Bypass/Neutral”.
**Accept:** Meter ballistics look right; bypass equals bit‑transparent path.

## Phase 5 — Core Processing Blocks (2–3 days)
- [ ] **Compressor** (ratio/threshold/attack/release/GR meter).
- [ ] **De‑Esser** (sibilant band listen, threshold, mix).
- [ ] **HPF/LPF** for voice cleanup (gentle slopes).
**Accept:** Null tests; GR meters reflect action; De‑Esser band solo works.

## Phase 6 — UX Guide & Cheat‑Sheet (1–2 days)
- [ ] `?` overlay shows mini diagrams + “try this” recipes.
- [ ] Modes: **Beginner** (Main knobs only) vs **Pro** (advanced params).
- [ ] TooltipWindow with one‑liners fed from `cheatsheet.json`.
**Accept:** Non‑blocking; keyboard focus safe; accessible tooltips.

## Phase 7 — Presets & State (0.5–1 day)
- [ ] Factory presets: “Podcast”, “Vlog”, “Sibilant Fix”, “Warmth”, “Aggressive Radio”.
- [ ] State save/restore, DAW automation parameters named clearly.
**Accept:** Presets serialize; parameters automate in DAW smoothly.

## Phase 8 — QA, Packaging, Docs (1–2 days)
- [ ] Smoke tests in Reaper/FL/Live/Logic (VST3 on Win; AU later on macOS).
- [ ] Code signing (when applicable), version bump script.
- [ ] Update docs, record quickstart video.
**Accept:** Build artifacts zip; user can install VST3 + read quickstart.

---

### Work Style
- Small PRs (<300 LOC) tied to roadmap checkboxes.
- “Definition of Done”: compiles on CI + minimal test + doc snippet updated.
