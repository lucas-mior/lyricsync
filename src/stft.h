#if !defined(STFT_H)
#define STFT_H

#include "cbase.h"
#include "fftw.h"

typedef struct StftPlan {
    int32 n_fft;
    int32 hop;
    int32 complex_count;

    FftwRealPlan fftw_plan;

    float *window;
    float *frame;
    float *real;
    float *imag;
    float *inverse;
} StftPlan;

static void stft_plan_init_empty(StftPlan *);
static bool stft_plan_init(StftPlan *, int32 n_fft, int32 hop);
static int32 stft_frame_count(StftPlan *, int64);
static bool stft_forward_channel(StftPlan *, float *input, int64,
                                 float *output_real, float *output_imag,
                                 int32);
static bool stft_inverse_channel(StftPlan *, float *input_real,
                                 float *input_imag, int32, float *output,
                                 int64);
static void stft_plan_destroy(StftPlan *);

#endif /* STFT_H */
