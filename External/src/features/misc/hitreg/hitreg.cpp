#include "hitreg.h"
#include "../../aim/core/aim.h"
#include "../../../utility/struct/offsets.h"
#include "../../../utility/struct/world2screen.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <Windows.h>
#include <chrono>
#include <cmath>
#include <unordered_map>

namespace thenwefuckin::misc::hitreg
{
    static std::vector<event> g_events;

    static bool aimed_at(const node& character)
    {
        if (!character || !g_ctx.camera)
            return false;
        node head = character.find_child("Head");
        if (!head)
            return false;
        uintptr_t prim = head.primitive();
        if (!prim)
            return false;
        math::vec3 hp = g_proc->read<math::vec3>(prim + Offsets::Primitive::Position);
        if (hp.x == 0.0f && hp.y == 0.0f && hp.z == 0.0f)
            return false;
        int sw = GetSystemMetrics(SM_CXSCREEN);
        int sh = GetSystemMetrics(SM_CYSCREEN);
        if (sw <= 0 || sh <= 0)
            return false;
        math::vec2 sp{};
        if (!projection::to_screen(hp, g_ctx.view, (float)sw, (float)sh, sp))
            return false;
        float dx = sp.x - (float)sw * 0.5f;
        float dy = sp.y - (float)sh * 0.5f;
        return sqrtf(dx * dx + dy * dy) <= settings::aim_fov + 50.0f;
    }

    const std::vector<event>& events()
    {
        return g_events;
    }

    void poll()
    {
        g_events.clear();
        if (!(settings::hitsound_enabled && settings::hitsound_mode == 0))
            return;
        if (!g_ctx.ready || !g_proc || !g_proc->connected())
            return;

        static auto lastScan = std::chrono::steady_clock::now() - std::chrono::seconds(1);
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastScan).count() < 10)
            return;
        lastScan = now;

        bool shootDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        if (settings::aim_autoshoot_key != 0 && Menu::IsKeybindDown(settings::aim_autoshoot_key))
            shootDown = true;
        static auto lastShotTime = std::chrono::steady_clock::now();
        if (shootDown)
            lastShotTime = now;
        bool shootingRecently = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastShotTime).count() < 350;
        bool aimInUse = thenwefuckin::aim::debug_in_use();

        static std::unordered_map<uintptr_t, float> prevHp;
        auto list = g_ctx.player_list();
        for (auto& entry : list)
        {
            if (entry.addr == g_ctx.local_player.addr)
            {
                prevHp.erase(entry.addr);
                continue;
            }
            node character{ g_proc->read<uintptr_t>(entry.addr + Offsets::Player::ModelInstance) };
            if (!character)
                continue;
            float hp = 0.0f;
            node humanoid = find_live_humanoid(character, &hp, nullptr);
            if (!humanoid)
                continue;
            auto it = prevHp.find(entry.addr);
            if (it != prevHp.end() && it->second > 0.1f && hp == 0.0f)
                hp = g_proc->read<float>(humanoid.addr + Offsets::Humanoid::Health);
            if (it != prevHp.end() && it->second > 0.1f && hp < it->second - 0.5f && shootingRecently)
            {
                bool mine = thenwefuckin::aim::debug_recent_player(entry.addr);
                if (!mine && !aimInUse)
                    mine = aimed_at(character);
                if (mine)
                    g_events.push_back({ character });
            }
            prevHp[entry.addr] = hp;
        }
        for (auto it = prevHp.begin(); it != prevHp.end();)
        {
            bool found = false;
            for (auto& p : list)
            {
                if (p.addr == it->first)
                {
                    found = true;
                    break;
                }
            }
            if (found)
                ++it;
            else
                it = prevHp.erase(it);
        }
    }
}
