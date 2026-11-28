# Quirewise Media

Audio and subtitle providers absorbed from the restored v0.3 libraries:

- audio metadata/decryption/containers (WAV, MP3, FLAC, APE, WMA, AIFF, CAF,
  Matroska, AC3, DTS, TTA, TAK, MPC, ALAC, OPUS, QMC/KGM/NCM, …)
- subtitle readers/writers (SRT, ASS/SSA, TTML, WebVTT, MicroDVD, SCC, SUB, …)

The package has no v0.3 build dependency and no objcopy step. Exported symbols
use the `qwmedia_*` namespace (`qwmedia_audio_*`, `qwmedia_subtitle_*`).

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release `
  -DQUIREWISE_CORE_SOURCE_DIR=../quirewise-core `
  -DQUIREWISE_BASE_SOURCE_DIR=../quirewise-base
cmake --build build
ctest --test-dir build --output-on-failure
```

CMake target: `Quirewise::Media`. Public provider headers:
`quirewise/audio/audio.h`, `quirewise/subtitle/subtitle.h`.
