//注：本头文件使用AI生成，因为作者实在不会写了


#include<bits/stdc++.h>
using namespace std;

class FastIO {
    private:
        static constexpr int SZ = 1 << 20;   // 1MB 缓冲
        char in[SZ], out[SZ];
        int ip = 0, il = 0, op = 0;
    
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
    
    public:
        FastIO()  = default;
        ~FastIO() { flush(); }               // 程序退出自动刷出
        FastIO(const FastIO&) = delete;      // 禁止拷贝，保证全局唯一
        FastIO& operator=(const FastIO&) = delete;
    
        void flush() {
            if (op) { fwrite(out, 1, op, stdout); op = 0; }
        }
    
        /* ================= 输入 ================= */
    
        // 整数（int / long long / unsigned 等，排除 char）
        template <typename T,
                  enable_if_t<is_integral_v<T> && !is_same_v<T, char>, int> = 0>
        FastIO& operator>>(T& x) {
            x = 0;
            bool neg = false;
            int c = gchar();
            while (c != EOF && !isdigit(c) && c != '-') c = gchar();
            if (c == '-') { neg = true; c = gchar(); }
            while (isdigit(c)) { x = x * 10 + (c - '0'); c = gchar(); }
            if (neg) x = -x;
            return *this;
        }
    
        // 浮点
        template <typename T, enable_if_t<is_floating_point_v<T>, int> = 0>
        FastIO& operator>>(T& x) {
            x = 0;
            bool neg = false, dot = false;
            T base = 1;
            int c = gchar();
            while (c != EOF && !isdigit(c) && c != '-' && c != '.') c = gchar();
            if (c == '-') { neg = true; c = gchar(); }
            while (isdigit(c) || c == '.') {
                if (c == '.') dot = true;
                else if (!dot) x = x * 10 + (c - '0');
                else { base /= 10; x += (c - '0') * base; }
                c = gchar();
            }
            if (neg) x = -x;
            return *this;
        }
    
        // char（跳过空白）
        FastIO& operator>>(char& c) {
            do { c = (char)gchar(); } while (c != EOF && isspace((unsigned char)c));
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
    
        /* ================= 输出 ================= */
    
        template <typename T,
                  enable_if_t<is_integral_v<T> && !is_same_v<T, char>, int> = 0>
        FastIO& operator<<(T x) {
            if (x < 0) { pchar('-'); x = -x; }
            char tmp[32]; int n = 0;
            do { tmp[n++] = char('0' + x % 10); x /= 10; } while (x);
            while (n--) pchar(tmp[n]);
            return *this;
        }
    
        FastIO& operator<<(char c)              { pchar(c); return *this; }
        FastIO& operator<<(const char* s)       { while (*s) pchar(*s++); return *this; }
        FastIO& operator<<(const string& s)     { for (char c : s) pchar(c); return *this; }
    };
    
    
    FastIO io;
    