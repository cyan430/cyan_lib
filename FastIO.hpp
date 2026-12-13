//注：本头文件使用AI生成，因为作者实在不会写了

#if defined(CYAN_FASTIO_BOOL_Yes) && defined(CYAN_FASTIO_BOOL_True)
    #error "CYAN_FASTIO_BOOL_Yes and CYAN_FASTIO_BOOL_True cannot be defined together"
#endif

#include"HEAD.hpp"


class FastIO {
    private:
        static constexpr int SZ = 1 << 20;   // 1MB 缓冲
        char in[SZ], out[SZ];
        int ip = 0, il = 0, op = 0;
        int fprec = 6;

        // ---- 底层字节操作 ----
        inline int gchar() {
            if (ip == il) {
                il = (int)fread(in, 1, SZ, stdin);
                ip = 0;
                if (il == 0) return EOF;
            }
            return in[ip++];
        }
        inline void pchar(char c) {
            if (op == SZ) flush();
            out[op++] = c;
        }

        // ---- 整数读写 ----
        template <typename T>
        FastIO& in_int(T& x) {
            using U = make_unsigned_t<T>;
            U v = 0;
            bool neg = false;
            int c = gchar();
            while (c != EOF && !isdigit(c) && c != '-') c = gchar();
            if (c == '-') { neg = true; c = gchar(); }
            while (c != EOF && isdigit(c)) { v = v * 10 + (c - '0'); c = gchar(); }
            x = neg ? (T)(U(0) - v) : (T)v;
            return *this;
        }
        template <typename T>
        void out_int(T x) {
            using U = make_unsigned_t<T>;
            bool neg = false;
            U u = (U)x;
            if constexpr (is_signed_v<T>) {
                if (x < 0) { neg = true; u = U(0) - u; }
            }
            char tmp[64]; int n = 0;
            do { tmp[n++] = char('0' + int(u % 10)); u /= 10; } while (u);
            if (neg) pchar('-');
            while (n--) pchar(tmp[n]);
        }
        FastIO& out_float(long double x) {
            char tmp[512];
            int n = snprintf(tmp, sizeof(tmp), "%.*Lf", fprec, x);
            if (n > 0) {
                if (n > (int)sizeof(tmp) - 1) n = (int)sizeof(tmp) - 1;
                for (int i = 0; i < n; i++) pchar(tmp[i]);
            }
            return *this;
        }

    public:
        FastIO()  = default;
        ~FastIO() { flush(); }               // 程序退出自动刷出
        FastIO(const FastIO&) = delete;      // 禁止拷贝，保证全局唯一
        FastIO& operator=(const FastIO&) = delete;

        void flush() {
            if (op) { fwrite(out, 1, op, stdout); op = 0; }
        }
        FastIO& setprecision(int p) {        // 浮点输出保留几位小数
            fprec = p < 0 ? 0 : p;
            if (fprec > 100) fprec = 100;
            return *this;
        }

        /* ================= 输入 ================= */

        // 整数（int / long long / unsigned / __int128 等，排除 char、bool）
        template <typename T,
                  enable_if_t<is_integral_v<T> && !is_same_v<T, char> && !is_same_v<T, bool>, int> = 0>
        FastIO& operator>>(T& x) {
            return in_int(x);
        }

        // 浮点
        template <typename T, enable_if_t<is_floating_point_v<T>, int> = 0>
        FastIO& operator>>(T& x) {
            x = 0;
            bool neg = false, dot = false;
            T base = 1;
            int c = gchar();
            while (c != EOF && !isdigit(c) && c != '-' && c != '.' && c != '+') c = gchar();
            if (c == '-') { neg = true; c = gchar(); }
            else if (c == '+') c = gchar();
            while (c != EOF && (isdigit(c) || c == '.')) {
                if (c == '.') dot = true;
                else if (!dot) x = x * 10 + (c - '0');
                else { base /= 10; x += (c - '0') * base; }
                c = gchar();
            }
            if (c == 'e' || c == 'E') {
                int es = 1;
                c = gchar();
                if (c == '-') { es = -1; c = gchar(); }
                else if (c == '+') c = gchar();
                int e = 0;
                while (c != EOF && isdigit(c)) {
                    if (e < 10000) e = e * 10 + (c - '0');
                    c = gchar();
                }
                T p = 1;
                for (int i = 0; i < e; i++) p *= 10;
                if (es > 0) x *= p;
                else x /= p;
            }
            if (neg) x = -x;
            return *this;
        }

        // char（跳过空白）
        FastIO& operator>>(char& c) {
            int x;
            do { x = gchar(); } while (x != EOF && isspace((unsigned char)x));
            c = (char)x;
            return *this;
        }

        // 字符数组（按空白切分，超长截断）
        template <size_t N>
        FastIO& operator>>(char (&s)[N]) {
            size_t len = 0;
            int c = gchar();
            while (c != EOF && isspace((unsigned char)c)) c = gchar();
            while (c != EOF && !isspace((unsigned char)c)) {
                if (len + 1 < N) s[len++] = (char)c;
                c = gchar();
            }
            if (N) s[len] = '\0';
            return *this;
        }

        // string（按空白切分）
        FastIO& operator>>(string& s) {
            s.clear();
            int c = gchar();
            while (c != EOF && isspace((unsigned char)c)) c = gchar();
            while (c != EOF && !isspace((unsigned char)c)) {
                s.push_back((char)c);
                c = gchar();
            }
            return *this;
        }

        // bool（按整数读，非 0 就是 true）
        FastIO& operator>>(bool& x) {
            int v = 0;
            in_int(v);
            x = (v != 0);
            return *this;
        }

        /* ================= 输出 ================= */

        // 整数（int / long long / unsigned / __int128 等，排除 char、bool）
        template <typename T,
                  enable_if_t<is_integral_v<T> && !is_same_v<T, char> && !is_same_v<T, bool>, int> = 0>
        FastIO& operator<<(T x) {
            out_int(x);
            return *this;
        }

        // 浮点（默认 6 位小数，用 setprecision 改）
        template <typename T, enable_if_t<is_floating_point_v<T>, int> = 0>
        FastIO& operator<<(T x) {
            return out_float((long double)x);
        }

        FastIO& operator<<(char c)              { pchar(c); return *this; }
        FastIO& operator<<(bool x) {
#if defined(CYAN_FASTIO_BOOL_True)
            return *this << (x ? "True" : "False");
#elif defined(CYAN_FASTIO_BOOL_Yes)
            return *this << (x ? "Yes" : "No");
#else
            pchar(x ? '1' : '0');
            return *this;
#endif
        }
        FastIO& operator<<(const char* s)       { while (*s) pchar(*s++); return *this; }
        FastIO& operator<<(const string& s)     { for (char c : s) pchar(c); return *this; }
    };


    FastIO io;
