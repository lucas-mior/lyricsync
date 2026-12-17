#if !defined(FFTW_H)
#define FFTW_H

#include "cbase.h"

typedef struct FftwRealPlan {
    int32 n_fft;
    int32 complex_count;

    float *real;
    void *spectrum;
    void *forward_plan;
    void *inverse_plan;
} FftwRealPlan;

static void fftw_real_plan_init_empty(FftwRealPlan *);
static bool fftw_real_plan_init(FftwRealPlan *, int32);
static bool fftw_real_forward(FftwRealPlan *, float *input,
                              float *output_real, float *output_imag);
static bool fftw_real_inverse(FftwRealPlan *, float *input_real,
                              float *input_imag, float *output);
static void fftw_real_plan_destroy(FftwRealPlan *);

#endif /* FFTW_H */
