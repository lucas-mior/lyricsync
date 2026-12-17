#if !defined(LYRICS_H)
#define LYRICS_H

#include "cbase.h"
#include "pipeline.h"

#define LRC_MATRIX_AT(VALUES, NCOLS, ROW, COLUMN) \
  ((VALUES)[(ROW)*(NCOLS) + (COLUMN)])

#if !defined(LYRICS_API)
#if defined(_WIN32)
#define LYRICS_API __declspec(dllexport)
#elif CC_GCC || CC_CLANG
#define LYRICS_API __attribute__((visibility("default")))
#else
#define LYRICS_API
#endif
#endif

LYRICS_API void lyrics_config_init(LrcPipelineConfig *);
LYRICS_API bool lyrics_extract_vocals(LrcPipelineConfig *,
                                      LrcVocalsExtractResult *);
LYRICS_API bool lyrics_generate_lrc(LrcPipelineConfig *,
                                    LrcPipelineGenerateResult *);
LYRICS_API int32 lyrics_main(int32, char **);

#endif /* LYRICS_H */
