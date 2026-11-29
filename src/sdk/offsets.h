#pragma once
#include <cstdint>

namespace off
{
    namespace fake_datamodel
    {
        inline constexpr std::uint64_t pointer        = 0x8e16368;
        inline constexpr std::uint64_t real_datamodel = 0x1f8;
    }

    namespace instance
    {
        inline constexpr std::uint64_t children_start = 0x70;
        inline constexpr std::uint64_t children_end   = 0x08;
        inline constexpr std::uint64_t name           = 0x68;
    }

    namespace players
    {
        inline constexpr std::uint64_t local_player = 0x118;
    }

    namespace player
    {
        inline constexpr std::uint64_t model_instance = 0x2a0;
    }

    namespace humanoid
    {
        inline constexpr std::uint64_t health             = 0x184;
        inline constexpr std::uint64_t max_health         = 0x1a0;
        inline constexpr std::uint64_t humanoid_root_part = 0x460;
    }

    namespace basepart
    {
        inline constexpr std::uint64_t primitive = 0x178;
    }

    namespace primitive
    {
        inline constexpr std::uint64_t position = 0xd4;
        inline constexpr std::uint64_t size     = 0x1c4;
        inline constexpr std::uint64_t rotation = 0xb0;
        inline constexpr std::uint64_t flags    = 0x1be;
        inline constexpr std::uint64_t linear_velocity = 0xe0;
    }

    namespace visual_engine
    {
        inline constexpr std::uint64_t pointer     = 0x8896b98;
        inline constexpr std::uint64_t view_matrix = 0x1b0;
        inline constexpr std::uint64_t dimensions  = 0xb10;
    }

    namespace workspace
    {
        inline constexpr std::uint64_t current_camera = 0x4a0;
    }

    namespace camera
    {
        inline constexpr std::uint64_t cframe          = 0x18;
        inline constexpr std::uint64_t rotation        = 0xc0;
        inline constexpr std::uint64_t position        = 0xe4;
        inline constexpr std::uint64_t camera_subject  = 0xb0;
        inline constexpr std::uint64_t camera_type     = 0x287;
        inline constexpr std::uint64_t field_of_view   = 0x80;
    }

    namespace primitive_flags
    {
        inline constexpr std::uint8_t anchored = 0x2;
    }

    namespace humanoid_walkspeed
    {
        inline constexpr std::uint64_t value = 0x1c8;
        inline constexpr std::uint64_t check = 0x39c;
    }
}
