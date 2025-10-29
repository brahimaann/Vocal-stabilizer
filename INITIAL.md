# INITIAL SETUP (Windows + VS2022 + Python Prototype)

> Timezone: America/Chicago. Date: 2025‑10‑29.

## Prereqs
- Visual Studio 2022 (Desktop development with C++)
- CMake ≥ 3.25
- Git
- Python 3.11+ (`py -3.11 -m venv .venv`)

### Verify
```powershell
cmake --version
git --version
py --version
```

## Track A — Python Prototype (fast path)
```powershell
cd prototypes\py-spectrum
py -3.11 -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install --upgrade pip
pip install -r requirements.txt
python main.py
```
If `sounddevice` fails, install latest audio drivers or run PowerShell as admin.

## Track B — JUCE VST3 + Standalone
```powershell
# From repo root
mkdir build && cd build
cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release
```
Outputs:
- Standalone app: `VocalStabilizer_artefacts/.../Standalone`
- VST3: `VocalStabilizer_artefacts/.../VST3/VocalStabilizer.vst3`

> Tip: If CMake can't find JUCE, ensure internet access for FetchContent or add JUCE as a submodule and `FetchContent_MakeAvailable(juce)` will pick it up.

## DAW Test (Reaper example)
- Copy `.vst3` to `%COMMONPROGRAMFILES%\VST3\`
- Launch DAW → Rescan plugins → Insert “Vocal Stabilizer”.

## Common Windows Pitfalls
- **'cmake' not recognized**: restart shell after install; ensure CMake added to PATH.
- **MSBuild toolset missing**: install VS “C++ CMake tools for Windows” workload.
- **No audio in prototype**: check microphone permission in Windows Privacy settings.
