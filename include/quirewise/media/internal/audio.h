#ifndef QUIREWISE_MEDIA_AUDIO_H
#define QUIREWISE_MEDIA_AUDIO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum QwMediaAudioStatus {
    QWMEDIA_AUDIO_OK = 0,
    QWMEDIA_AUDIO_INVALID_ARGUMENT = 1,
    QWMEDIA_AUDIO_UNSUPPORTED = 2,
    QWMEDIA_AUDIO_FORMAT_ERROR = 3,
    QWMEDIA_AUDIO_OUT_OF_MEMORY = 4,
    QWMEDIA_AUDIO_RESOURCE_LIMIT = 5,
    QWMEDIA_AUDIO_INTERNAL_ERROR = 6,
    QWMEDIA_AUDIO_END = 7
} QwMediaAudioStatus;

typedef enum QwMediaAudioInputFormat {
    QWMEDIA_AUDIO_INPUT_WAV = 1,
    QWMEDIA_AUDIO_INPUT_W64,
    QWMEDIA_AUDIO_INPUT_AIFF,
    QWMEDIA_AUDIO_INPUT_CAF,
    QWMEDIA_AUDIO_INPUT_DSF,
    QWMEDIA_AUDIO_INPUT_DFF,
    QWMEDIA_AUDIO_INPUT_DSS,
    QWMEDIA_AUDIO_INPUT_M4A,
    QWMEDIA_AUDIO_INPUT_MATROSKA,
    QWMEDIA_AUDIO_INPUT_WEBM,
    QWMEDIA_AUDIO_INPUT_MPC,
    QWMEDIA_AUDIO_INPUT_WMA,
    QWMEDIA_AUDIO_INPUT_AU,
    QWMEDIA_AUDIO_INPUT_AAC,
    QWMEDIA_AUDIO_INPUT_FLAC,
    QWMEDIA_AUDIO_INPUT_MP2,
    QWMEDIA_AUDIO_INPUT_MP3,
    QWMEDIA_AUDIO_INPUT_AMR,
    QWMEDIA_AUDIO_INPUT_AC3,
    QWMEDIA_AUDIO_INPUT_DTS,
    QWMEDIA_AUDIO_INPUT_TTA,
    QWMEDIA_AUDIO_INPUT_TAK,
    QWMEDIA_AUDIO_INPUT_WAVPACK,
    QWMEDIA_AUDIO_INPUT_VOC,
    QWMEDIA_AUDIO_INPUT_APE,
    QWMEDIA_AUDIO_INPUT_OGG
} QwMediaAudioInputFormat;

typedef enum QwMediaAudioCodec {
    QWMEDIA_AUDIO_CODEC_UNKNOWN = 0,
    QWMEDIA_AUDIO_CODEC_PCM,
    QWMEDIA_AUDIO_CODEC_ALAW,
    QWMEDIA_AUDIO_CODEC_MULAW,
    QWMEDIA_AUDIO_CODEC_ADPCM,
    QWMEDIA_AUDIO_CODEC_AAC,
    QWMEDIA_AUDIO_CODEC_FLAC,
    QWMEDIA_AUDIO_CODEC_MP1,
    QWMEDIA_AUDIO_CODEC_MP2,
    QWMEDIA_AUDIO_CODEC_MP3,
    QWMEDIA_AUDIO_CODEC_AMR_NB,
    QWMEDIA_AUDIO_CODEC_AMR_WB,
    QWMEDIA_AUDIO_CODEC_AC3,
    QWMEDIA_AUDIO_CODEC_MLP,
    QWMEDIA_AUDIO_CODEC_TRUEHD,
    QWMEDIA_AUDIO_CODEC_EAC3,
    QWMEDIA_AUDIO_CODEC_DTS,
    QWMEDIA_AUDIO_CODEC_TTA,
    QWMEDIA_AUDIO_CODEC_TAK,
    QWMEDIA_AUDIO_CODEC_WAVPACK,
    QWMEDIA_AUDIO_CODEC_APE,
    QWMEDIA_AUDIO_CODEC_OPUS,
    QWMEDIA_AUDIO_CODEC_OGG_FLAC,
    QWMEDIA_AUDIO_CODEC_SPEEX,
    QWMEDIA_AUDIO_CODEC_VORBIS,
    QWMEDIA_AUDIO_CODEC_IMA_ADPCM,
    QWMEDIA_AUDIO_CODEC_MS_ADPCM,
    QWMEDIA_AUDIO_CODEC_PCM_U8,
    QWMEDIA_AUDIO_CODEC_PCM_S8,
    QWMEDIA_AUDIO_CODEC_PCM_S16LE,
    QWMEDIA_AUDIO_CODEC_PCM_S16BE,
    QWMEDIA_AUDIO_CODEC_PCM_S24LE,
    QWMEDIA_AUDIO_CODEC_PCM_S24BE,
    QWMEDIA_AUDIO_CODEC_PCM_S32LE,
    QWMEDIA_AUDIO_CODEC_PCM_S32BE,
    QWMEDIA_AUDIO_CODEC_PCM_F32LE,
    QWMEDIA_AUDIO_CODEC_PCM_F32BE,
    QWMEDIA_AUDIO_CODEC_PCM_F64LE,
    QWMEDIA_AUDIO_CODEC_PCM_F64BE,
    QWMEDIA_AUDIO_CODEC_PCM_ALAW,
    QWMEDIA_AUDIO_CODEC_PCM_MULAW,
    QWMEDIA_AUDIO_CODEC_IMA4,
    QWMEDIA_AUDIO_CODEC_MACE,
    QWMEDIA_AUDIO_CODEC_DSD,
    QWMEDIA_AUDIO_CODEC_DST,
    QWMEDIA_AUDIO_CODEC_DSS,
    QWMEDIA_AUDIO_CODEC_MP4_AUDIO,
    QWMEDIA_AUDIO_CODEC_ALAC,
    QWMEDIA_AUDIO_CODEC_MATROSKA_AUDIO,
    QWMEDIA_AUDIO_CODEC_MPC,
    QWMEDIA_AUDIO_CODEC_WMA,
    QWMEDIA_AUDIO_CODEC_MPEG_AUDIO,
    QWMEDIA_AUDIO_CODEC_GSM,
    QWMEDIA_AUDIO_CODEC_ATRAC1,
    QWMEDIA_AUDIO_CODEC_AIFF_AUDIO,
    QWMEDIA_AUDIO_CODEC_QDESIGN,
    QWMEDIA_AUDIO_CODEC_QDMC,
    QWMEDIA_AUDIO_CODEC_QDM2,
    QWMEDIA_AUDIO_CODEC_QCELP,
    QWMEDIA_AUDIO_CODEC_ILBC
} QwMediaAudioCodec;

typedef struct QwMediaAudioInfo {
    QwMediaAudioInputFormat input_format;
    QwMediaAudioCodec codec;
    uint32_t sample_rate;
    uint16_t channels;
    uint32_t channel_mask;
    uint64_t sample_count;
    uint8_t has_metadata;
} QwMediaAudioInfo;

typedef struct QwMediaAudioBlockAddition {
    const uint8_t *data;
    size_t size;
    uint64_t id;
} QwMediaAudioBlockAddition;

typedef struct QwMediaAudioPacket {
    const uint8_t *data;
    size_t size;
    /* Timestamp and duration use the units supplied by the format parser. */
    uint64_t pts;
    uint32_t duration;
    int64_t discard_padding_ns;
    const QwMediaAudioBlockAddition *block_additions;
    size_t block_addition_count;
    uint8_t decoder_header[8];
    uint8_t decoder_header_size;
    uint8_t no_pts;
} QwMediaAudioPacket;

typedef struct QwMediaAudioReader QwMediaAudioReader;

/*
 * Input bytes are borrowed until qwmedia_audio_reader_close. Track selection is
 * one-based for M4A, Matroska, and WebM; zero selects the default track.
 */
QwMediaAudioStatus qwmedia_audio_reader_open(const uint8_t *data,
                                   size_t size,
                                   QwMediaAudioInputFormat input_format,
                                   size_t requested_track,
                                   QwMediaAudioReader **out_reader);

/*! Fill sample rate, channels and duration for an open reader. */
QwMediaAudioStatus qwmedia_audio_reader_get_info(const QwMediaAudioReader *reader,
                                       QwMediaAudioInfo *out_info);

/* Packet data and block additions are borrowed until the next call or close. */
/* Returns QW_AUDIO_OK for a packet, QW_AUDIO_END at end, or another status. */
QwMediaAudioStatus qwmedia_audio_reader_next_packet(QwMediaAudioReader *reader,
                                          QwMediaAudioPacket *out_packet);

/*! Close an audio reader; NULL is accepted. */
void qwmedia_audio_reader_close(QwMediaAudioReader *reader);

/*! Return a static name for a codec id. */
const char *qwmedia_audio_codec_name(QwMediaAudioCodec codec);

#ifdef __cplusplus
}
#endif

#endif
