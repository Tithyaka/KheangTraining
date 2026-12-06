#include "TrainingProgress.h"

#include <cmath>
#include <mutex>

namespace {
struct State {
    uint32_t sessions_completed = 0;
    double best_score = 0.0;
    double score_total = 0.0;
    uint32_t total_minutes = 0;
    uint32_t daily_goal_minutes = 30;
};
State state;
std::mutex guard;
}  // namespace

extern "C" KTProgress kt_get_progress(void) {
    std::lock_guard<std::mutex> lock(guard);
    KTProgress progress;
    progress.sessions_completed = state.sessions_completed;
    progress.best_score = state.best_score;
    progress.average_score =
        state.sessions_completed == 0
            ? 0.0
            : state.score_total / static_cast<double>(state.sessions_completed);
    progress.total_minutes = state.total_minutes;
    progress.daily_goal_minutes = state.daily_goal_minutes;
    return progress;
}

extern "C" int kt_record_session(double score, uint32_t duration_minutes) {
    if (!std::isfinite(score) || score < 0.0 || score > 100.0) return 0;
    if (duration_minutes < 1 || duration_minutes > 1440) return 0;
    std::lock_guard<std::mutex> lock(guard);
    state.sessions_completed += 1;
    if (score > state.best_score) state.best_score = score;
    state.score_total += score;
    state.total_minutes += duration_minutes;
    return 1;
}

extern "C" int kt_set_daily_goal(uint32_t minutes) {
    if (minutes < 1 || minutes > 600) return 0;
    std::lock_guard<std::mutex> lock(guard);
    state.daily_goal_minutes = minutes;
    return 1;
}

extern "C" void kt_reset_progress(void) {
    std::lock_guard<std::mutex> lock(guard);
    state = State{};
}
