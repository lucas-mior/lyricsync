#if !defined(AUDIO_H)
#define AUDIO_H

#include "cbase.h"
#include "audio_formats.h"

typedef struct AudioIoFormat {
    int32 sample_rate;
    int32 channel_count;
} AudioIoFormat;

typedef struct AudioFileInfo {
    int32 sample_rate;
    int32 channel_count;
    int64 estimated_frame_count;

    double duration_seconds;
} AudioFileInfo;

typedef struct AudioBuffer {
    float *left;
    float *right;

    int64 frame_count;
    int32 sample_rate;
    int32 channel_count;
} AudioBuffer;

#define ENUM_NAME AudioCompareMode
#define ENUM_BITFLAGS 0
#define ENUM_PREFIX_ AUDIO_COMPARE_MODE_
#define ENUM_FIELDS                             \
    XX(AUDIO_COMPARE_MODE_STRICT)               \
    XX(AUDIO_COMPARE_MODE_TOLERANT)             \
    XX(AUDIO_COMPARE_MODE_OFFSET_TOLERANT)      \
    XX(AUDIO_COMPARE_MODE_SNR)
#define XENUMS_NO_TESTS 1
#include "cbase/xenums.c"
#undef XENUMS_NO_TESTS

typedef struct AudioCompareOptions {
    enum AudioCompareMode mode;

    int64 max_offset_frames;
    int64 max_length_delta_frames;

    float max_abs_error;
    float max_rms_error;
    double min_snr_db;
} AudioCompareOptions;

typedef struct AudioCompareResult {
    enum AudioCompareMode mode;

    bool decoded;
    bool valid;
    bool finite;
    bool length_ok;
    bool passed;

    int64 expected_frames;
    int64 actual_frames;
    int64 compared_frames;
    int64 compared_samples;
    int64 length_delta_frames;
    int64 best_offset_frames;
    int64 nan_samples;
    int64 infinite_samples;

    float max_abs_error;
    float rms_error;
    float expected_peak;
    float actual_peak;
    double snr_db;
} AudioCompareResult;

#if TESTING
typedef struct AudioTestSineOptions {
    AudioIoFormat format;

    double duration_seconds;
    double frequency_hz;
    float amplitude;
} AudioTestSineOptions;

static void audio_test_sine_options_init(AudioTestSineOptions *);
static bool audio_test_generate_sine_wav(char *path, AudioTestSineOptions *,
                                         char *ffmpeg_path);
static void audio_file_info_init(AudioFileInfo *);
static bool audio_file_info_read(AudioFileInfo *, char *path,
                                 char *ffprobe_path);
static bool audio_read_file(AudioBuffer *, char *path, char *ffmpeg_path);
#endif

static void audio_io_format_init(AudioIoFormat *);
static bool audio_io_format_valid(AudioIoFormat *);
static void audio_buffer_init(AudioBuffer *);
static void audio_buffer_destroy(AudioBuffer *);
static bool audio_check_ffmpeg(char *);
static bool audio_can_decode_file(char *path, char *ffmpeg_path);
static bool audio_read_file_format(AudioBuffer *, char *path, AudioIoFormat *,
                                   char *ffmpeg_path);
static bool audio_write_file_format(AudioBuffer *, char *path,
                                    char *container_format, AudioIoFormat *,
                                    char *ffmpeg_path);

#endif /* AUDIO_H */
