#pragma once

#include <array>
#include <cstddef>
#include <cstdlib>
#include <string_view>
#include <algorithm>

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

#if CHECK_CPP >= 202002L
#ifndef ANSI_COLOR
#  define ANSI_COLOR ff4d4a
#endif

#define ANSI_STR_(x) #x
#define ANSI_STR(x)  ANSI_STR_(x)

constexpr bool ansi_is_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

// ANSI_COLOR 必须是 6 位十六进制（如 ff4d4a），不合法启动时退出 6767002
constexpr bool ansi_color_valid() {
    constexpr char s[] = "0x" ANSI_STR(ANSI_COLOR);
    constexpr std::size_t n = sizeof(s) - 1;
    if (n != 8) return false;
    for (std::size_t i = 2; i < 8; ++i) if (!ansi_is_hex(s[i])) return false;
    return true;
}

constexpr bool ansi_color_is_676767() {
    constexpr char s[] = "0x" ANSI_STR(ANSI_COLOR);
    constexpr std::size_t n = sizeof(s) - 1;
    if (n != 8) return false;
    return s[2] == '6' && s[3] == '7' && s[4] == '6' &&
           s[5] == '7' && s[6] == '6' && s[7] == '7';
}

struct AnsiColor {
    std::array<char, 20> buf{};        // "\033[38;2;255;255;255m" 最长 20 字节
    std::size_t len{};
    constexpr std::string_view sv() const { return { buf.data(), len }; }
};

template <std::size_t N>
struct fixed_string {
    static constexpr std::size_t size = N;
    char data[N]{};
    constexpr fixed_string(const char (&s)[N]) { std::copy_n(s, N, data); }
};

consteval unsigned hex_digit(char c) {
    return c <= '9' ? unsigned(c - '0')
                    : unsigned((c | 0x20) - 'a' + 10);
}

template <fixed_string S>
consteval AnsiColor make_ansi(bool fg) {
    if (S.size != 9) return {};
    for (int i = 2; i < 8; ++i) if (!ansi_is_hex(S.data[i])) return {};
    unsigned v = 0;
    for (int i = 2; i < 8; ++i) v = v * 16 + hex_digit(S.data[i]);

    AnsiColor out{};
    char* p = out.buf.data();
    *p++ = '\033'; *p++ = '[';
    *p++ = fg ? '3' : '4'; *p++ = '8'; *p++ = ';'; *p++ = '2'; *p++ = ';';
    for (int i = 0; i < 3; ++i) {
        if (i) *p++ = ';';
        unsigned x = (v >> (16 - 8 * i)) & 0xFF;
        char t[3]; int n = 0;
        do { t[n++] = char('0' + x % 10); x /= 10; } while (x);
        while (n) *p++ = t[--n];
    }
    *p++ = 'm';
    out.len = std::size_t(p - out.buf.data());
    return out;
}

// inline constexpr 变量模板 → 静态存储期，.sv 永不悬垂
template <fixed_string S> inline constexpr AnsiColor ansi_fg_v = make_ansi<S>(true);
template <fixed_string S> inline constexpr AnsiColor ansi_bg_v = make_ansi<S>(false);

// ── 对外宏 ──
#define ANSI_FG_COLOR (::ansi_fg_v<"0x" ANSI_STR(ANSI_COLOR)>.sv())
#define ANSI_BG_COLOR (::ansi_bg_v<"0x" ANSI_STR(ANSI_COLOR)>.sv())
#define ANSI_RESET    "\033[0m"

// 可选：拿数值 0xff4d4a
#define ANSI_COLOR_HEX_(x)     (0x ## x)
#define ANSI_COLOR_HEX_IMPL(x) ANSI_COLOR_HEX_(x)
#define ANSI_COLOR_HEX         ANSI_COLOR_HEX_IMPL(ANSI_COLOR)

namespace cyanlib_detail {
    inline struct AnsiColorCheck {
        AnsiColorCheck() {
            if (!ansi_color_valid()) exit(6767002);
        }
    } g_ansi_color_check;
}
#endif