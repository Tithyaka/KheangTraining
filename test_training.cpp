#include <cmath>
#include <iostream>
#include <limits>

#include "TrainingProgress.h"

#define CHECK(x)                                        \
    do {                                                \
        if (!(x)) {                                     \
            std::cerr << "Failed: " << #x << '\n';      \
            return 1;                                   \
        }                                               \
    } while (0)

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main() {
    kt_reset_progress();
    KTProgress p = kt_get_progress();
    CHECK(p.sessions_completed == 0);
    CHECK(near(p.best_score, 0.0) && near(p.average_score, 0.0));
    CHECK(p.total_minutes == 0 && p.daily_goal_minutes == 30);

    CHECK(kt_record_session(80.0, 20));
    CHECK(kt_record_session(100.0, 40));
    CHECK(kt_set_daily_goal(45));

    // Invalid input must be rejected and change nothing.
    CHECK(!kt_record_session(-1.0, 20));
    CHECK(!kt_record_session(101.0, 20));
    CHECK(!kt_record_session(std::numeric_limits<double>::quiet_NaN(), 20));
    CHECK(!kt_record_session(50.0, 0));
    CHECK(!kt_record_session(50.0, 1441));
    CHECK(!kt_set_daily_goal(0));
    CHECK(!kt_set_daily_goal(601));

    p = kt_get_progress();
    CHECK(p.sessions_completed == 2);
    CHECK(near(p.best_score, 100.0));
    CHECK(near(p.average_score, 90.0));
    CHECK(p.total_minutes == 60);
    CHECK(p.daily_goal_minutes == 45);

    kt_reset_progress();
    p = kt_get_progress();
    CHECK(p.sessions_completed == 0 && p.total_minutes == 0);
    CHECK(p.daily_goal_minutes == 30);

    std::cout << "All training progress tests passed.\n";
    return 0;
}
