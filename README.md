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

## Subtitle timelines

The subtitle readers keep audio container metadata separate from the timed-text
model. Every parsed document is normalized to ascending start time; cues with
the same start time remain in their source order (stable ordering). Overlapping
SRT and WebVTT cues are retained, including WebVTT cue settings on WebVTT
round trips; converting WebVTT to SRT reports dropped settings in the report
note.

Times are exposed in milliseconds. Non-millisecond source bases are converted
with round-half-up: TTML frame times and fractional seconds, ASS/SSA
centiseconds, and MicroDVD/SCC frame bases. Writers that must reduce precision
also round half-up and report the loss: ASS/SSA and LRC round to centiseconds.
TTML writes 64-bit millisecond clock times through `100000:59:59.999`; larger
values are rejected as a resource limit instead of wrapping.
An ASS/SSA cue whose rounded end would equal its rounded start is extended to
one centisecond and the report note says so. SCC rejects cues that would
collapse or overlap on its 30 fps, 33 ms-frame grid instead of emitting an
invalid caption stream. Audio-only input (for example WAV with no subtitle
track) is rejected by the subtitle parser; it is never treated as an empty
timeline. See [MIGRATION.md](MIGRATION.md) for the before/after timing examples,
API scope, version window and rollback guidance, and [CHANGELOG.md](CHANGELOG.md)
for the batch summary.
