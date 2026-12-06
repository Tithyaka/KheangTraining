#include "KheangMenu.h"
#include <cmath>
#include <mutex>
namespace {
constexpr KMSettings defaults{1.0, 1.0, 2000};
KMSettings settings = defaults;
std::mutex guard;
}
extern "C" KMSettings km_get_settings(void) {
    std::lock_guard<std::mutex> lock(guard);
    return settings;
}
extern "C" int km_set_recoil_scale(double value) {
    if (!std::isfinite(value) || value < 0.0 || value > 2.0) return 0;
    std::lock_guard<std::mutex> lock(guard);
    settings.recoil_scale = value;
    return 1;
}
extern "C" int km_set_speed_scale(double value) {
    if (!std::isfinite(value) || value < 0.5 || value > 2.0) return 0;
    std::lock_guard<std::mutex> lock(guard);
    settings.speed_scale = value;
    return 1;
}
extern "C" int km_set_parachute_delay(uint32_t milliseconds) {
    if (milliseconds > 10000) return 0;
    std::lock_guard<std::mutex> lock(guard);
    settings.parachute_delay_ms = milliseconds;
    return 1;
}
extern "C" void km_reset_settings(void) {
    std::lock_guard<std::mutex> lock(guard);
    settings = defaults;
}
