#include "hitsound.h"
#include "../hitreg/hitreg.h"
#include "../../../menu/overlay/settings.h"
#include "../../../menu/core/gui/menu.h"
#include <Windows.h>
#include <mmsystem.h>
#include <filesystem>
#include <fstream>
#include <cmath>
#include <algorithm>
#pragma comment(lib, "winmm.lib")

namespace thenwefuckin::misc::hitsound
{
    static std::vector<std::string> g_sounds;
    static bool g_initialized = false;

    static void create_default_wav(const std::string& path, float freq)
    {
        uint32_t sampleRate = 44100;
        float duration = 0.12f;
        uint32_t numSamples = static_cast<uint32_t>(sampleRate * duration);
        uint32_t dataSize = numSamples * 2;
        uint32_t fileSize = 36 + dataSize;
        std::ofstream f(path, std::ios::binary);
        if (!f.is_open()) return;
        f.write("RIFF", 4);
        f.write(reinterpret_cast<const char*>(&fileSize), 4);
        f.write("WAVE", 4);
        f.write("fmt ", 4);
        uint32_t sub1 = 16;
        f.write(reinterpret_cast<const char*>(&sub1), 4);
        uint16_t audioFormat = 1;
        f.write(reinterpret_cast<const char*>(&audioFormat), 2);
        uint16_t numChannels = 1;
        f.write(reinterpret_cast<const char*>(&numChannels), 2);
        f.write(reinterpret_cast<const char*>(&sampleRate), 4);
        uint32_t byteRate = sampleRate * 2;
        f.write(reinterpret_cast<const char*>(&byteRate), 4);
        uint16_t blockAlign = 2;
        f.write(reinterpret_cast<const char*>(&blockAlign), 2);
        uint16_t bits = 16;
        f.write(reinterpret_cast<const char*>(&bits), 2);
        f.write("data", 4);
        f.write(reinterpret_cast<const char*>(&dataSize), 4);
        for (uint32_t i = 0; i < numSamples; ++i)
        {
            float t = static_cast<float>(i) / static_cast<float>(sampleRate);
            float env = expf(-t * 30.0f);
            float wave = sinf(2.0f * 3.14159265f * freq * t);
            int16_t sample = static_cast<int16_t>(wave * env * 28000.0f);
            f.write(reinterpret_cast<const char*>(&sample), 2);
        }
    }

    void refresh_sounds()
    {
        g_sounds.clear();
        std::error_code ec;
        if (!std::filesystem::exists("sounds", ec))
        {
            std::filesystem::create_directories("sounds", ec);
        }
        bool hasFiles = false;
        for (const auto& entry : std::filesystem::directory_iterator("sounds", ec))
        {
            if (entry.is_regular_file())
            {
                auto ext = entry.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
                if (ext == ".wav")
                {
                    hasFiles = true;
                    break;
                }
            }
        }
        if (!hasFiles)
        {
            create_default_wav("sounds/ding.wav", 1200.0f);
            create_default_wav("sounds/bell.wav", 850.0f);
        }
        for (const auto& entry : std::filesystem::directory_iterator("sounds", ec))
        {
            if (entry.is_regular_file())
            {
                auto ext = entry.path().extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
                if (ext == ".wav")
                {
                    g_sounds.push_back(entry.path().filename().string());
                }
            }
        }
        std::sort(g_sounds.begin(), g_sounds.end());
    }

    std::vector<std::string> get_sound_list()
    {
        if (!g_initialized || g_sounds.empty())
        {
            refresh_sounds();
            g_initialized = true;
        }
        return g_sounds;
    }

    void play()
    {
        auto list = get_sound_list();
        if (list.empty())
            return;
        int idx = settings::hitsound_selected;
        if (idx < 0 || idx >= static_cast<int>(list.size()))
            idx = 0;
        std::string fullPath = "sounds/" + list[idx];
        DWORD vol16 = static_cast<DWORD>(std::clamp(settings::hitsound_volume / 100.0f, 0.0f, 1.0f) * 65535.0f);
        DWORD vol = (vol16 & 0xFFFF) | ((vol16 & 0xFFFF) << 16);
        waveOutSetVolume(0, vol);
        PlaySoundA(fullPath.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    }

    void open_folder()
    {
        std::error_code ec;
        if (!std::filesystem::exists("sounds", ec))
        {
            std::filesystem::create_directories("sounds", ec);
        }
        char full[MAX_PATH]{};
        GetFullPathNameA("sounds", MAX_PATH, full, NULL);
        ShellExecuteA(NULL, "open", full, NULL, NULL, SW_SHOWNORMAL);
    }

    void run()
    {
        if (!settings::hitsound_enabled)
            return;
        static bool lastShootDown = false;
        bool shootDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        if (settings::aim_autoshoot_key != 0 && Menu::IsKeybindDown(settings::aim_autoshoot_key))
            shootDown = true;
        bool justShot = shootDown && !lastShootDown;
        lastShootDown = shootDown;
        if (settings::hitsound_mode == 1)
        {
            if (justShot)
                play();
            return;
        }
        if (!hitreg::events().empty())
            play();
    }
}
