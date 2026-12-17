#if !defined(MDX_H)
#define MDX_H

#include "cbase.h"
#include "audio.h"
#include "ort.h"
#include "stft.h"
#include "progress.h"

#define MDX_MODEL_OUTPUT_NAMES "vocals|instrumental"

#define MDX_MODEL_OUTPUT_VALUES(XX)                              \
    XX(MDX_MODEL_OUTPUT_VOCALS, "vocals")                        \
    XX(MDX_MODEL_OUTPUT_INSTRUMENTAL, "instrumental")

#define ENUM_NAME MdxModelOutput
#define ENUM_BITFLAGS 0
#define ENUM_PREFIX_ MDX_MODEL_OUTPUT_
#define MDX_MODEL_OUTPUT_ENUM_FIELD(e, name) XX(e)
#define ENUM_FIELDS MDX_MODEL_OUTPUT_VALUES(MDX_MODEL_OUTPUT_ENUM_FIELD)
#define XENUMS_NO_TESTS 1
#include "cbase/xenums.c"
#undef XENUMS_NO_TESTS
#undef MDX_MODEL_OUTPUT_ENUM_FIELD

#define MDX_CLIP_MODE_NAMES "clamp|none"

#define MDX_CLIP_MODE_VALUES(XX)                                 \
    XX(MDX_CLIP_MODE_CLAMP, "clamp")                             \
    XX(MDX_CLIP_MODE_NONE, "none")

#define ENUM_NAME MdxClipMode
#define ENUM_BITFLAGS 0
#define ENUM_PREFIX_ MDX_CLIP_MODE_
#define MDX_CLIP_MODE_ENUM_FIELD(e, name) XX(e)
#define ENUM_FIELDS MDX_CLIP_MODE_VALUES(MDX_CLIP_MODE_ENUM_FIELD)
#define XENUMS_NO_TESTS 1
#include "cbase/xenums.c"
#undef XENUMS_NO_TESTS
#undef MDX_CLIP_MODE_ENUM_FIELD

typedef struct MdxConfig {
    int32 sample_rate;
    int32 channel_count;
    int32 dim_c;
    int32 n_fft;
    int32 hop;
    int32 dim_f;
    int32 dim_t;
    int32 chunk_seconds;
    int32 margin_seconds;

    int32 chunk_size;
    int32 trim;
    int32 gen_size;

    float compensate;
    bool denoise;

    enum MdxModelOutput model_output;
    enum MdxClipMode clip_mode;
} MdxConfig;

typedef struct MdxModelInfo {
    char *input_name;
    char *output_name;

    int32 batch_size;
    int32 channel_count;
    int32 dim_f;
    int32 dim_t;

    bool input_shape_dynamic;
    bool output_shape_dynamic;
} MdxModelInfo;

static void mdx_config_init(MdxConfig *);
static bool mdx_config_prepare(MdxConfig *);
static int64 mdx_input_tensor_len(MdxConfig *);
static bool mdx_pack_input(MdxConfig *, StftPlan *, float *left,
                           float *right, int64 frame_count,
                           float *tensor, int64 tensor_len);
static bool mdx_unpack_output(MdxConfig *, StftPlan *,
                              float *tensor, int64 tensor_len,
                              float *left, float *right, int64 frame_count);
static bool mdx_process_song_with_progress(MdxConfig *, StftPlan *,
                                           OrtContext *, OrtModel *,
                                           AudioBuffer *input,
                                           AudioBuffer *output, bool);
static void mdx_model_info_init_empty(MdxModelInfo *);
static bool mdx_model_inspect(MdxModelInfo *, MdxConfig *, OrtModel *);

#endif /* MDX_H */
