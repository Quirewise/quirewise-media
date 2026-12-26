# Subtitle timing compatibility and rollback

This note covers the subtitle timeline behavior delivered for Media 0.9.x in
the M5 C1 candidate. It is an English migration guide for callers that compare
output timestamps or cue order against goldens produced by an older binary.
Audio providers and container metadata are unchanged.

## API and replacement scope

No public signature, status code, ABI version or ownership rule is replaced.
Existing entry points remain the supported interface:

- `qwmedia_subtitle_parse` and `qwmedia_subtitle_parse_text_document` produce
  the normalized timeline;
- `qwmedia_subtitle_get_info` and `qwmedia_subtitle_get_cue` read it;
- `qwmedia_subtitle_write` writes a parsed document;
- `qwmedia_subtitle_free` and `qwmedia_subtitle_buffer_free` retain their
  release contracts.

No new symbol is required to adopt the change. Static builds must be relinked.
A process loading a replacement shared library with the same ABI can use the
new behavior without source changes, but should review the timing examples
below. There are no deprecated entry points or scheduled removals in this
batch. The supported behavior window is the current Media 0.9.x package; older
released behavior remains available by restoring the previous source or
binary.

## Changed behavior

| Area | Before | After | What migrators should do |
| --- | --- | --- | --- |
| Cue ordering | Parsed file order, including unsorted starts | Ascending start time; equal starts stay in source order | Already chronological files keep their order. Consumers depending on unsorted source order should stop relying on it or retain the old reader. |
| TTML frame rate | Root `ttp:frameRate` was ignored when an XML declaration or leading comment preceded `<tt>`; otherwise used | Root frame rate is read after the XML prolog, comments and doctype | Re-run timing goldens for TTML with a frame-rate attribute. |
| TTML precision | Frame, fractional-second and fractional-unit digits truncated to milliseconds | Half-up rounding to milliseconds, including carry into the next second; checked overflow | Allow up to rounding of the source unit; use a tie case such as one frame at 16 fps to test. |
| TTML writer time range | Cue times were narrowed to 32-bit milliseconds and wrapped above `1193:02:47.295` | Times are written as 64-bit milliseconds up to the parser's `100000:59:59.999` clock window; larger cues are rejected with `QW_STATUS_ERR_RESOURCE_LIMIT` and a report note | Remove reliance on wrapped large timestamps; split or reject cues outside the supported clock window. |
| ASS/SSA short cues | Start and end rounded independently, so a sub-centisecond cue could be emitted with equal times | If rounded end would equal rounded start, end is extended to one centisecond and the report note says `short cues extended` | Update goldens only for cues shorter than one centisecond after rounding; longer cues keep the same half-up rule. |
| LRC reduction | Start truncated toward zero to centiseconds; report said `truncated` | Start rounded half up to centiseconds; report says `rounded` | Regenerate LRC goldens and update any test matching the note text. |

### Before and after examples

TTML with `ttp:frameRate="16"` on the root:

```xml
<p begin="00:00:00:01" end="00:00:02.0005">example</p>
```

- With an XML declaration before `<tt>`, the old reader ignored the root frame
  rate and reported `33 ms`; the new reader reports `63 ms` (`62.5` rounded
  half up). Without the declaration, the old value was truncated to `62 ms`.
- The end `2.0005 s` was previously truncated to `2000 ms`; it is now
  `2001 ms`. `00:00:00.9995` now carries to `1000 ms`.
- Offset forms such as `1.5ms` now become `2 ms`, and fractional hours,
  minutes and seconds are resolved to milliseconds rather than discarded.

ASS/SSA written from an SRT cue `00:00:00,001 --> 00:00:00,004`:

```text
# before
Dialogue: ...,0:00:00.00,0:00:00.00,...
# after
Dialogue: ...,0:00:00.00,0:00:00.01,...
```

The new report note includes `short cues extended`. A cue
`00:00:01,005 --> 00:00:01,994` still rounds to `0:00:01.01,0:00:01.99`; this
half-up behavior for ordinary ASS output is unchanged.

LRC written from `00:00:00,995 --> 00:00:02,000`:

```text
# before (truncated)
[00:00.99]half up
# after (rounded half up)
[00:01.00]half up
```

The new report says `start times are rounded to centiseconds`. LRC still has
no per-cue end field; readers infer five seconds from each start.

## What did not change

SRT and WebVTT remain millisecond-exact on write, retain overlapping cues and
their identifiers; WebVTT cue settings survive WebVTT output and are reported
when dropped for SRT. MicroDVD still uses its rational frame rate and nearest
frame, and SCC still uses its 30 fps/33 ms frame grid with explicit rejection
of collapsed or overlapping cues. AAC/WAV/KGM and other audio metadata paths
are outside this subtitle change.

## Verification and rollback data

The regression and red-baseline logs are in the internal M5 C1 evidence.
Representative public checks are `quirewise_media_subtitle_timeline`,
`quirewise_media_subtitle_srt`, `quirewise_media_subtitle_ttml_parse`,
`quirewise_media_subtitle_ttml_write` and `quirewise_media_subtitle_write`.
No file on disk is upgraded or rewritten in place by this library change, and
no stored format version changes. Keep the original subtitle files and the
previous library/executable for rollback. To roll back, restore the previous
binary or source revision and rebuild. New outputs use the syntax accepted by
old readers, and old non-collapsed outputs remain readable by the new library,
with timing differences bounded by the rounding unit described above. Old ASS
goldens containing a collapsed zero-length cue are the exception: the new
reader keeps rejecting such a cue, while regenerating it with the new writer
extends the end. Returning to old LRC/ASS goldens requires the old binary
because a new run intentionally remains rounded.
