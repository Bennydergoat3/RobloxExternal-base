#pragma once
#include <string>
#include <vector>
struct ImFont;
inline ImFont* g_fontSmall = nullptr;
inline ImFont* g_espFonts[8] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
extern bool g_menuOpen;
extern bool g_vsync;
extern bool g_streamProof;
extern int g_fpsCap;
extern float g_localSpeed;
