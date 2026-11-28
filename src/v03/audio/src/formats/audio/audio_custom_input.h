#ifndef QUIREWISE_MEDIA_AUDIO_CUSTOM_INPUT_H
#define QUIREWISE_MEDIA_AUDIO_CUSTOM_INPUT_H

#include "audio_ape_parser.h"
#include "audio_aiff_ima4_parser.h"
#include "audio_aiff_codec_parser.h"
#include "audio_aiff_mace_parser.h"
#include "audio_amr_parser.h"
#include "audio_dolby_digital_parser.h"
#include "audio_aiff_g711_parser.h"
#include "audio_adts_parser.h"
#include "audio_au_parser.h"
#include "audio_caf_aac_parser.h"
#include "audio_caf_ac3_parser.h"
#include "audio_caf_amr_parser.h"
#include "audio_caf_alac_parser.h"
#include "audio_caf_mace_parser.h"
#include "audio_caf_mpeg_parser.h"
#include "audio_caf_qdesign_parser.h"
#include "audio_caf_qcelp_parser.h"
#include "audio_caf_g711_parser.h"
#include "audio_caf_gsm_parser.h"
#include "audio_caf_ilbc_parser.h"
#include "audio_caf_ima4_parser.h"
#include "audio_dts_parser.h"
#include "audio_dff_parser.h"
#include "audio_dss_parser.h"
#include "audio_dsf_parser.h"
#include "audio_mp4_parser.h"
#include "audio_flac_parser.h"
#include "audio_mpeg_parser.h"
#include "audio_ogg_opus_parser.h"
#include "audio_ogg_flac_parser.h"
#include "audio_ogg_speex_parser.h"
#include "audio_ogg_vorbis_parser.h"
#include "audio_pcm_parser.h"
#include "audio_tta_parser.h"
#include "audio_tak_parser.h"
#include "audio_wavpack_parser.h"
#include "audio_voc_parser.h"
#include "audio_wave_ima_parser.h"
#include "audio_wave_g711_parser.h"
#include "audio_wave_ms_parser.h"
#include "audio_matroska_parser.h"
#include "audio_mpc_parser.h"
#include "audio_asf_parser.h"
#include "audio_wave_mpeg_parser.h"
#include "audio_wave_mpeg1_parser.h"
#include "audio_wave_gsm_parser.h"
#include "audio_wave_dts_parser.h"

typedef enum QwMediaAudioCustomInputKind {
    QWMEDIA_AUDIO_CUSTOM_INPUT_NONE = 0,
    QWMEDIA_AUDIO_CUSTOM_INPUT_PCM,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AU_ULAW,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AU_ALAW,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AU_ADPCM,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AAC_ADTS,
    QWMEDIA_AUDIO_CUSTOM_INPUT_FLAC,
    QWMEDIA_AUDIO_CUSTOM_INPUT_MP2,
    QWMEDIA_AUDIO_CUSTOM_INPUT_MP3,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AMR_NB,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AMR_WB,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AC3,
    QWMEDIA_AUDIO_CUSTOM_INPUT_EAC3,
    QWMEDIA_AUDIO_CUSTOM_INPUT_DTS,
    QWMEDIA_AUDIO_CUSTOM_INPUT_TTA,
    QWMEDIA_AUDIO_CUSTOM_INPUT_TAK,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVPACK,
    QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_U8,
    QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_S16LE,
    QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ADPCM_SBPRO_4,
    QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ADPCM_SBPRO_3,
    QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ADPCM_SBPRO_2,
    QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ADPCM_CT,
    QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_ALAW,
    QWMEDIA_AUDIO_CUSTOM_INPUT_VOC_MULAW,
    QWMEDIA_AUDIO_CUSTOM_INPUT_APE,
    QWMEDIA_AUDIO_CUSTOM_INPUT_OGG_OPUS,
    QWMEDIA_AUDIO_CUSTOM_INPUT_OGG_FLAC,
    QWMEDIA_AUDIO_CUSTOM_INPUT_OGG_SPEEX,
    QWMEDIA_AUDIO_CUSTOM_INPUT_OGG_VORBIS,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_IMA,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MS_ADPCM,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MS_ADPCM_CUSTOM_COEFFICIENTS,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_ALAW,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MULAW,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_ALAW,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_MULAW,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_IMA4,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_MACE,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_IMA4,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_G711,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_AAC,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_ALAC,
    QWMEDIA_AUDIO_CUSTOM_INPUT_DSF,
    QWMEDIA_AUDIO_CUSTOM_INPUT_DFF,
    QWMEDIA_AUDIO_CUSTOM_INPUT_DSS,
    QWMEDIA_AUDIO_CUSTOM_INPUT_MP4,
    QWMEDIA_AUDIO_CUSTOM_INPUT_MATROSKA,
    QWMEDIA_AUDIO_CUSTOM_INPUT_MPC,
    QWMEDIA_AUDIO_CUSTOM_INPUT_ASF_WMA,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MP3,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_MPEG1,
    QWMEDIA_AUDIO_CUSTOM_INPUT_AIFF_CODEC,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_MPEG,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_MACE,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_GSM,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_AMR,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_AC3,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_QDESIGN,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_QCELP,
    QWMEDIA_AUDIO_CUSTOM_INPUT_CAF_ILBC,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_GSM_MS,
    QWMEDIA_AUDIO_CUSTOM_INPUT_WAVE_DTS
} QwMediaAudioCustomInputKind;

typedef struct QwMediaAudioCustomInput {
    QwMediaAudioCustomInputKind kind;
    uint32_t sample_rate;
    uint16_t channels;
    uint32_t channel_mask;
    uint64_t sample_count;
    int has_metadata;
    size_t packet_position;
    size_t adts_block_index;
    size_t packet_size_table_position;
    uint64_t packet_sample_position;
    uint32_t voc_silence_remaining;
    uint8_t voc_silence_buffer[QWMEDIA_AUDIO_VOC_SILENCE_PACKET_SAMPLES];
    QwMediaAudioPcmSource pcm;
    QwMediaAudioAuSource au;
    QwMediaAudioCafAacSource caf_aac;
    QwMediaAudioCafAc3Source caf_ac3;
    QwMediaAudioCafAmrSource caf_amr;
    QwMediaAudioCafAlacSource caf_alac;
    QwMediaAudioCafMaceSource caf_mace;
    QwMediaAudioCafGsmSource caf_gsm;
    QwMediaAudioCafIlbcSource caf_ilbc;
    QwMediaAudioCafQdesignSource caf_qdesign;
    QwMediaAudioCafQcelpSource caf_qcelp;
    QwMediaAudioCafMpegSource caf_mpeg;
    QwMediaAudioCafG711Source caf_g711;
    QwMediaAudioCafIma4Source caf_ima4;
    QwMediaAudioDsfSource dsf;
    QwMediaAudioDffSource dff;
    QwMediaAudioDssSource dss;
    QwMediaAudioMp4Source mp4;
    QwMediaAudioMatroskaSource matroska;
    QwMediaAudioMpcSource mpc;
    QwMediaAudioAsfSource asf;
    QwMediaAudioAdtsSource adts;
    QwMediaAudioFlacSource flac;
    QwMediaAudioMpegSource mpeg;
    QwMediaAudioAmrSource amr;
    QwMediaAudioDolbyDigitalSource dolby_digital;
    QwMediaAudioDtsSource dts;
    QwMediaAudioWaveDtsSource wave_dts;
    QwMediaAudioTtaSource tta;
    QwMediaAudioTakSource tak;
    QwMediaAudioWavpackSource wavpack;
    QwMediaAudioVocSource voc;
    QwMediaAudioVocCursor voc_cursor;
    QwMediaAudioApeSource ape;
    QwMediaAudioOggOpusSource ogg_opus;
    QwMediaAudioOggFlacSource ogg_flac;
    QwMediaAudioOggSpeexSource ogg_speex;
    QwMediaAudioOggVorbisSource ogg_vorbis;
    QwMediaAudioWaveImaSource wave_ima;
    QwMediaAudioWaveMsSource wave_ms;
    QwMediaAudioWaveG711Source wave_g711;
    QwMediaAudioWaveMpegSource wave_mpeg;
    QwMediaAudioWaveMpeg1Source wave_mpeg1;
    QwMediaAudioWaveGsmSource wave_gsm_ms;
    QwMediaAudioAiffG711Source aiff_g711;
    QwMediaAudioAiffIma4Source aiff_ima4;
    QwMediaAudioAiffMaceSource aiff_mace;
    QwMediaAudioAiffCodecSource aiff_codec;
    size_t packet_index;
    uint8_t *ogg_selected_data;
    size_t ogg_selected_size;
    QwMediaAudioOggPacketBuffer ogg_packet_buffer;
    uint8_t *dsf_packet_data;
    size_t dsf_packet_capacity;
    uint8_t *matroska_packet_data;
    size_t matroska_packet_capacity;
    uint8_t *wave_ms_pcm_buffer;
    size_t wave_ms_pcm_capacity;
    size_t dss_payload_position;
    uint8_t dss_swap;
    uint8_t dss_previous_byte;
    uint8_t dss_packet_data[QWMEDIA_AUDIO_DSS_SP_PACKET_SIZE + 1u];
    QwMediaAudioMp4Cursor mp4_cursor;
} QwMediaAudioCustomInput;

typedef struct QwMediaAudioCustomPacket {
    const uint8_t *data;
    size_t size;
    uint64_t pts;
    uint32_t duration;
    /* Signed Matroska DiscardPadding value, in nanoseconds. */
    int64_t discard_padding_ns;
    /* Raw Matroska BlockAdditional payloads associated with this packet. */
    const QwMediaAudioMatroskaBlockAdditions *block_additions;
    uint8_t decoder_header[8];
    uint8_t decoder_header_size;
    uint8_t no_pts;
} QwMediaAudioCustomPacket;

/* requested_audio_track is one-based; zero selects the default audio track.
 * Returns 1 for a parsed input, QW_STATUS_ERR_UNSUPPORTED for unsupported formats or
 * variants, or another PAGE error. No generic demux fallback is implied.
 */
int qwmedia_audio_custom_input_parse(const uint8_t *data,
                                size_t size,
                                QwInputFormat input_format,
                                size_t requested_audio_track,
                                QwMediaAudioCustomInput *input);

/* Releases buffers allocated while iterating custom packets. */
void qwmedia_audio_custom_input_dispose(QwMediaAudioCustomInput *input);

/* Packet bytes remain borrowed until the next packet call or dispose. */
/* Returns 1 with a packet, 0 at end of input, or a PAGE error. */
int qwmedia_audio_custom_input_next_packet(QwMediaAudioCustomInput *input,
                                      QwMediaAudioCustomPacket *packet);

int qwmedia_audio_custom_matroska_input_parse(const uint8_t *data,
                                         size_t size,
                                         QwInputFormat input_format,
                                         size_t requested_audio_track,
                                         QwMediaAudioCustomInput *input);
int qwmedia_audio_custom_matroska_input_next_packet(QwMediaAudioCustomInput *input,
                                               QwMediaAudioCustomPacket *packet);
void qwmedia_audio_custom_matroska_input_dispose(QwMediaAudioCustomInput *input);
int qwmedia_audio_custom_tak_input_parse(const uint8_t *data,
                                    size_t size,
                                    QwMediaAudioCustomInput *input);
int qwmedia_audio_custom_tak_input_next_packet(QwMediaAudioCustomInput *input,
                                          QwMediaAudioCustomPacket *packet);
#endif
