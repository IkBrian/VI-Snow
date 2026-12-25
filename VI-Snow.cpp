// VI-Snow: F11 turns the game's own unused snow on and off (GTA VI 1.0.2.1 only).
// Snow on the ground, roofs, trees and parked cars, and rain/weather falling as snow.
// Snow addresses from kGierek/dynamic-weather-seasons; this code is separate.
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <cstdint>

static const DWORD GameImageSize = 184995840;  // game_scarlett_master.exe 1.0.2.1
static const DWORD GameTimestamp = 0x6AF783D4;

static const size_t RvaSnowRenderer = 0x92E32C8;  // pointer to the snow renderer
static const size_t RvaGroundTex    = 0x9165038;  // the ground snow's texture
static const size_t RvaWhiteTex     = 0x9F361D0;  // the game's plain white texture
static const size_t RvaSnowFraction = 0x9E6FFD0 + 8;  // weather override: how much falls as snow (float)
static const size_t RvaDrawPass     = 0x9E6FEC1;  // forces the lit weather-particle pass (byte)
static const size_t RvaCityArea     = 0x6176240;  // SW corner of Vice City's cover-tile area (read-only const)

static const size_t RMode = 0x220, ROn = 0x810, RBuilt = 0x218, RSpot = 0x3F0;  // in the renderer
static const float CityCorner[2] = {-3584.0f, -4096.0f};
static const float Nowhere[2]    = {1.0e9f, 1.0e9f};  // the game has no city tiles: use the ground texture there too

static char logPath[MAX_PATH];

static void Log(const char* msg)
{
    HANDLE f = CreateFileA(logPath, FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    SYSTEMTIME t; GetLocalTime(&t);
    char line[256]; int n = snprintf(line, sizeof line, "%02d:%02d:%02d %s\r\n", t.wHour, t.wMinute, t.wSecond, msg);
    DWORD w; WriteFile(f, line, (DWORD)n, &w, nullptr);
    CloseHandle(f);
}

static bool Copy(void* dst, const void* src, size_t n)
{
    __try { memcpy(dst, src, n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
template <class T> static bool Rd(uintptr_t at, T& v) { return at && Copy(&v, (void*)at, sizeof v); }
template <class T> static bool Wr(uintptr_t at, const T& v)
{
    T now; if (!Rd(at, now)) return false;
    if (!memcmp(&now, &v, sizeof v)) return true;  // most ticks write nothing
    if (Copy((void*)at, &v, sizeof v)) return true;
    DWORD old;  // read-only memory (the city area): unprotect for the write
    if (!VirtualProtect((void*)at, sizeof v, PAGE_READWRITE, &old)) return false;
    bool ok = Copy((void*)at, &v, sizeof v);
    VirtualProtect((void*)at, sizeof v, old, &old);
    return ok;
}

// The runner maps the game exe into its own memory; find it by its PE header.
static uintptr_t FindGame()
{
    MEMORY_BASIC_INFORMATION m;
    for (BYTE* a = nullptr; VirtualQuery(a, &m, sizeof m) == sizeof m; a = (BYTE*)m.BaseAddress + m.RegionSize)
    {
        if (m.State != MEM_COMMIT || (m.Protect & (PAGE_GUARD | PAGE_NOACCESS)) || m.RegionSize < 0x1000) continue;
        IMAGE_DOS_HEADER dos; IMAGE_NT_HEADERS64 nt;
        if (!Copy(&dos, m.BaseAddress, sizeof dos) || dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew <= 0 || dos.e_lfanew > 0x800) continue;
        if (Copy(&nt, (BYTE*)m.BaseAddress + dos.e_lfanew, sizeof nt) && nt.Signature == IMAGE_NT_SIGNATURE &&
            nt.FileHeader.TimeDateStamp == GameTimestamp && nt.OptionalHeader.SizeOfImage == GameImageSize)
            return (uintptr_t)m.BaseAddress;
    }
    return 0;
}

// The game's own values, kept while the snow is on, to put back when it goes off.
struct Saved { uintptr_t r = 0; uint32_t mode; uint8_t on; uint64_t tex; float frac; uint8_t pass; };

struct Snow
{
    uintptr_t base = 0;
    Saved s;
    int rechecks = 0;
    ULONGLONG nextRecheck = 0;

    // The game only re-reads the snow mode once the camera moved 1 m from a kept spot: move the spot.
    void Recheck(uintptr_t r)
    {
        float x; if (Rd(r + RSpot, x) && x == x) Wr(r + RSpot, x + 100.0f);
    }

    void City(bool on)
    {
        float is[2]; const float* from = on ? CityCorner : Nowhere; const float* to = on ? Nowhere : CityCorner;
        if (Rd(base + RvaCityArea, is) && !memcmp(is, from, sizeof is)) Wr(base + RvaCityArea, *(const float(*)[2])to);
    }

    void Restore()
    {
        if (!s.r) return;
        uintptr_t r = 0;
        if (Rd(base + RvaSnowRenderer, r) && r == s.r) { Wr(r + RMode, s.mode); Wr(r + ROn, s.on); Recheck(r); }
        Wr(base + RvaGroundTex, s.tex);
        Wr(base + RvaSnowFraction, s.frac);
        Wr(base + RvaDrawPass, s.pass);
        City(false);
        s.r = 0;
        Log("snow off, the game's values back");
    }

    // Every half second: puts the snow on (or keeps it on), or leaves the game alone.
    void Tick(bool want, ULONGLONG now)
    {
        uintptr_t r = 0; uint64_t white = 0;
        if (!Rd(base + RvaSnowRenderer, r) || !r || !Rd(base + RvaWhiteTex, white) || !white) return;  // not in the world yet
        if (!want) { Restore(); return; }
        if (s.r != r)  // first time, or a new world: keep the game's own values
        {
            Saved n; n.r = r;
            if (!Rd(r + RMode, n.mode) || !Rd(r + ROn, n.on) || !Rd(base + RvaGroundTex, n.tex) ||
                !Rd(base + RvaSnowFraction, n.frac) || !Rd(base + RvaDrawPass, n.pass)) return;
            if (s.r) { n.tex = s.tex; n.frac = s.frac; n.pass = s.pass; }  // those are still ours from the last world
            s = n; rechecks = 0; nextRecheck = 0;
            Log("snow on");
        }
        Wr(r + RMode, (uint32_t)2);
        Wr(r + ROn, (uint8_t)1);
        Wr(base + RvaGroundTex, white);
        Wr(base + RvaSnowFraction, 1.0f);
        Wr(base + RvaDrawPass, (uint8_t)1);
        City(true);
        uint32_t built = 0; Rd(r + RBuilt, built);
        if (!built && rechecks < 120 && now >= nextRecheck) { Recheck(r); rechecks++; nextRecheck = now + 1000; }
    }
};

static bool OurWindowFocused()
{
    DWORD pid = 0; GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}

static DWORD WINAPI Main(LPVOID)
{
    Snow snow;
    for (int i = 0; i < 600 && !(snow.base = FindGame()); i++) Sleep(1000);
    if (!snow.base) { Log("game 1.0.2.1 not found: VI-Snow does nothing"); return 0; }
    Log("ready: F11 turns snow on and off");
    bool want = false, held = false;
    ULONGLONG last = 0;
    for (;;)
    {
        bool down = (GetAsyncKeyState(VK_F11) & 0x8000) && OurWindowFocused();
        if (down && !held) { want = !want; last = 0; }
        held = down;
        ULONGLONG now = GetTickCount64();
        if (now - last >= 500) { snow.Tick(want, now); last = now; }
        Sleep(30);
    }
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD why, LPVOID)
{
    if (why != DLL_PROCESS_ATTACH) return TRUE;
    DisableThreadLibraryCalls(self);
    GetModuleFileNameA(self, logPath, MAX_PATH);
    if (char* dot = strrchr(logPath, '.')) strcpy(dot, ".log");
    DeleteFileA(logPath);
    CloseHandle(CreateThread(nullptr, 0, Main, nullptr, 0, nullptr));
    return TRUE;
}

// Self-check against fake game memory: rundll32 VI-Snow.dll,Test (exit code 0 = passed).
extern "C" __declspec(dllexport) void CALLBACK Test(HWND, HINSTANCE, LPSTR, int)
{
    int fails = 0;
#define CHECK(c) do { if (!(c)) { fails++; char m[128]; snprintf(m, sizeof m, "FAIL line %d: %s", __LINE__, #c); Log(m); } } while (0)
    BYTE* img = (BYTE*)VirtualAlloc(nullptr, 0xA000000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    BYTE* rend = (BYTE*)VirtualAlloc(nullptr, 0x1000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    uintptr_t b = (uintptr_t)img, r = (uintptr_t)rend;
    *(uintptr_t*)(b + RvaSnowRenderer) = r;
    *(uint64_t*)(b + RvaWhiteTex) = 0x1111;
    *(uint64_t*)(b + RvaGroundTex) = 0x2222;
    *(float*)(b + RvaSnowFraction) = -1.0f;
    memcpy(img + RvaCityArea, CityCorner, sizeof CityCorner);
    *(float*)(r + RSpot) = 5.0f;
    DWORD old; VirtualProtect(img + RvaCityArea, 8, PAGE_READONLY, &old);  // as in the game

    Snow s; s.base = b;
    s.Tick(true, 0);
    CHECK(*(uint32_t*)(r + RMode) == 2 && *(uint8_t*)(r + ROn) == 1);
    CHECK(*(uint64_t*)(b + RvaGroundTex) == 0x1111 && *(float*)(b + RvaSnowFraction) == 1.0f && img[RvaDrawPass] == 1);
    CHECK(*(float*)(img + RvaCityArea) == Nowhere[0]);
    CHECK(*(float*)(r + RSpot) == 105.0f);
    s.Tick(true, 500);  // within a second: no second recheck
    CHECK(*(float*)(r + RSpot) == 105.0f);
    s.Tick(false, 1000);
    CHECK(*(uint32_t*)(r + RMode) == 0 && *(uint8_t*)(r + ROn) == 0);
    CHECK(*(uint64_t*)(b + RvaGroundTex) == 0x2222 && *(float*)(b + RvaSnowFraction) == -1.0f && img[RvaDrawPass] == 0);
    CHECK(*(float*)(img + RvaCityArea) == CityCorner[0]);
    *(uintptr_t*)(b + RvaSnowRenderer) = 0;  // not in the world: touches nothing
    s.Tick(true, 2000);
    CHECK(*(uint64_t*)(b + RvaGroundTex) == 0x2222);
    Log(fails ? "self-check FAILED" : "self-check passed");
    ExitProcess(fails);
}
