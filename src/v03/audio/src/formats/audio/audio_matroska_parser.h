#ifndef QUIREWISE_MEDIA_AUDIO_MATROSKA_PARSER_H
#define QUIREWISE_MEDIA_AUDIO_MATROSKA_PARSER_H

#include "audio_matroska_additions_parser.h"
#include "audio_wave_ms_format.h"

#include <stddef.h>
#include <stdint.h>

typedef enum QwMediaAudioMatroskaCodec {
    QWMEDIA_AUDIO_MATROSKA_CODEC_NONE = 0,
    QWMEDIA_AUDIO_MATROSKA_CODEC_AAC,
    QWMEDIA_AUDIO_MATROSKA_CODEC_OPUS,
    QWMEDIA_AUDIO_MATROSKA_CODEC_VORBIS,
    QWMEDIA_AUDIO_MATROSKA_CODEC_FLAC,
    QWMEDIA_AUDIO_MATROSKA_CODEC_ALAC,
    QWMEDIA_AUDIO_MATROSKA_CODEC_MP2,
    QWMEDIA_AUDIO_MATROSKA_CODEC_MP3,
    QWMEDIA_AUDIO_MATROSKA_CODEC_MP1,
    QWMEDIA_AUDIO_MATROSKA_CODEC_AC3,
    QWMEDIA_AUDIO_MATROSKA_CODEC_MLP,
    QWMEDIA_AUDIO_MATROSKA_CODEC_TRUEHD,
    QWMEDIA_AUDIO_MATROSKA_CODEC_EAC3,
    QWMEDIA_AUDIO_MATROSKA_CODEC_DTS,
    QWMEDIA_AUDIO_MATROSKA_CODEC_TTA,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_U8,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S8,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S16LE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S16BE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S24LE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S24BE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S32LE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_S32BE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_F32LE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_F32BE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_F64LE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_F64BE,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_ALAW,
    QWMEDIA_AUDIO_MATROSKA_CODEC_PCM_MULAW,
    QWMEDIA_AUDIO_MATROSKA_CODEC_ATRAC1,
    QWMEDIA_AUDIO_MATROSKA_CODEC_QDMC,
    QWMEDIA_AUDIO_MATROSKA_CODEC_QDM2,
    QWMEDIA_AUDIO_MATROSKA_CODEC_ADPCM_MS,
    QWMEDIA_AUDIO_MATROSKA_CODEC_ADPCM_IMA_WAV,
    QWMEDIA_AUDIO_MATROSKA_CODEC_WAVPACK
} QwMediaAudioMatroskaCodec;

typedef struct QwMediaAudioMatroskaSource {
    const uint8_t *data;
    size_t size;
    size_t segment_end;
    size_t next_cluster_position;
    size_t cluster_payload_position;
    size_t cluster_end;
    size_t cluster_child_position;
    uint64_t timecode_scale_ns;
    uint64_t cluster_timecode;
    uint64_t duration_us;
    uint64_t codec_delay_ns;
    uint64_t sample_count;
    uint64_t track_number;
    uint32_t channel_mask;
    uint16_t block_align;
    QwMediaAudioWaveMsFormat wave_ms_format;
    int selected_track_is_default;
    int has_opaque_block_addition_mapping;
    int has_block_additions;
    int is_mpeg1_acm_format;
    QwMediaAudioMatroskaBlockAdditions block_additions;
    int is_webm;
    QwMediaAudioMatroskaCodec codec;
    uint32_t sample_rate;
    uint32_t coded_sample_rate;
    uint32_t mpeg1_bitrate;
    uint16_t channels;
    uint16_t bits_per_sample;
    const uint8_t *codec_private;
    size_t codec_private_size;
    uint8_t generated_codec_private[10];
    uint8_t flac_streaminfo[34];
    size_t audio_track_count;
    const uint8_t *block_frames;
    size_t block_frames_size;
    size_t block_frame_offsets[256];
    size_t block_frame_sizes[256];
    uint16_t block_frame_count;
    uint16_t block_frame_index;
    int64_t block_discard_padding_ns;
    int cluster_loaded;
} QwMediaAudioMatroskaSource;

int qwmedia_audio_matroska_parse(const uint8_t *data,
                            size_t size,
                            size_t requested_audio_track,
                            QwMediaAudioMatroskaSource *source);

int qwmedia_audio_matroska_next_packet(QwMediaAudioMatroskaSource *source,
                                  const uint8_t **packet_data,
                                  size_t *packet_size,
                                  int64_t *discard_padding_ns,
                                  const QwMediaAudioMatroskaBlockAdditions **block_additions);

#endif
