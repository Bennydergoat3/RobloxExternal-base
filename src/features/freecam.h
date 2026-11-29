#pragma once

namespace freecam
{
    void start();
    void stop();

    void set_enabled(bool on);
    bool enabled();

    void set_speed(float units_per_second);
    float speed();

    void set_sensitivity(float radians_per_pixel);
    float sensitivity();

    void set_key(int vk);
    int key();
}
