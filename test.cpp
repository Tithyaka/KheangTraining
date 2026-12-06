#include "KheangMenu.h"
#include <cmath>
#include <iostream>
#include <limits>
#define CHECK(x) do { if (!(x)) { std::cerr << "Failed: " << #x << '\n'; return 1; } } while (0)
int main() {
    km_reset_settings();
    auto s = km_get_settings();
    CHECK(s.recoil_scale == 1.0 && s.speed_scale == 1.0 && s.parachute_delay_ms == 2000);
    CHECK(km_set_recoil_scale(0.75));
    CHECK(km_set_speed_scale(1.25));
    CHECK(km_set_parachute_delay(1500));
    CHECK(!km_set_speed_scale(-1.0));
    CHECK(!km_set_recoil_scale(std::numeric_limits<double>::quiet_NaN()));
    CHECK(!km_set_parachute_delay(10001));
    s = km_get_settings();
    CHECK(s.recoil_scale == 0.75 && s.speed_scale == 1.25 && s.parachute_delay_ms == 1500);
    km_reset_settings();
    s = km_get_settings();
    CHECK(s.recoil_scale == 1.0 && s.speed_scale == 1.0 && s.parachute_delay_ms == 2000);
    std::cout << "All local settings tests passed.\n";
}
