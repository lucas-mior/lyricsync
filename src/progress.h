#if !defined(PROGRESS_H)
#define PROGRESS_H

#include "cbase.h"

typedef struct LrcProgress {
    char *label;

    int64 current;
    int64 total;
    int32 width;
    int32 last_percent;
    int64 last_current;

    bool enabled;
    bool rendered;
    bool finished;
} LrcProgress;

static void lrc_progress_init(LrcProgress *, bool, char *, int64);
static void lrc_progress_begin(LrcProgress *);
static void lrc_progress_update(LrcProgress *, int64);
static void lrc_progress_finish(LrcProgress *);
static void lrc_progress_cancel(LrcProgress *);
static void lrc_progress_end_line(void);

#endif /* PROGRESS_H */
