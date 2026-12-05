#pragma once

#if defined(_MSVC_LANG)
    #define CHECK_CPP _MSVC_LANG
#else
    #define CHECK_CPP __cplusplus
#endif

#if CHECK_CPP < 201703L
    #error "cyanlib:Requires C++17 or later!"
#endif

//开启 ANSI
#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>

    inline void ansi_enable() {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        if (h == INVALID_HANDLE_VALUE) return;
        DWORD mode = 0;
        if (!GetConsoleMode(h, &mode)) return;
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#else
    inline void ansi_enable() {}
#endif

namespace cyanlib_detail {
    inline struct AnsiAutoInit {
        AnsiAutoInit() { ansi_enable(); }
    } g_ansi_init;
}