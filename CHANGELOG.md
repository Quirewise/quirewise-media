# Changelog

## Unreleased

### Fixed

- Subtitle readers now normalize cues to chronological start order with a
  stable merge sort; equal starts keep source order, overlaps are retained.
- TTML reads `ttp:frameRate` from the root element even after an XML
  declaration, comment or doctype. Frame, decimal-second and offset-unit
  conversions round half up to milliseconds with checked overflow.
- ASS/SSA and LRC writers round half up to centiseconds. ASS/SSA extends a cue
  whose rounded end would equal its start to one centisecond and reports it;
  LRC reports rounding instead of truncation and no longer risks truncating its
  diagnostic note.
- The TTML writer keeps full 64-bit millisecond times instead of narrowing to
  32 bits. Cues above `100000:59:59.999` are rejected with
  `QW_STATUS_ERR_RESOURCE_LIMIT` and a diagnostic rather than wrapping.
- Windows shared-library tests receive the built Media and Core DLL
  directories through `cmake -E env`; CTest no longer needs a manually edited
  `PATH` to launch the installed-style shared build.

### Added

- `tests/subtitle_timeline_test.c` regressions for ordering, overlapping
  SRT/WebVTT round trips, non-millisecond timebases, half-up carries and
  audio-only rejection.
- English `MIGRATION.md` with the behavior change table, before/after examples,
  replacement scope, version window, deprecation status and rollback data.

### Compatibility

Public C signatures and binary layout are unchanged. The timing behavior above
changes at the same API; see `MIGRATION.md` before replacing a static library
or shared object in a pipeline with golden subtitle times.
