#ifndef KHEANG_TRAINING_PROGRESS_H
#define KHEANG_TRAINING_PROGRESS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t sessions_completed;
    double best_score;
    double average_score;
    uint32_t total_minutes;
    uint32_t daily_goal_minutes;
} KTProgress;

/* Returns a snapshot of the current training progress. */
KTProgress kt_get_progress(void);

/* Records one completed practice session.
   score must be finite and between 0 and 100 inclusive.
   duration_minutes must be between 1 and 1440 inclusive.
   Returns 1 on success, 0 for invalid input. */
int kt_record_session(double score, uint32_t duration_minutes);

/* Sets the daily practice goal in minutes (1 to 600).
   Returns 1 on success, 0 for invalid input. */
int kt_set_daily_goal(uint32_t minutes);

/* Restores all progress to the defaults (no sessions, 30 minute goal). */
void kt_reset_progress(void);

#ifdef __cplusplus
}
#endif

#endif
