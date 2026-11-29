#pragma once

namespace aim
{
    void start();
    void stop();

    void set_enabled(bool on);
    bool enabled();

    void set_key(int vk);
    int key();

    void set_method(int method);
    int method();

    void set_hitbox(int hitbox);
    int hitbox();

    void set_mode(int mode);
    int mode();

    void set_smooth(float value);   
    float smooth();

    void set_fov(float pixels);
    float fov();
}
