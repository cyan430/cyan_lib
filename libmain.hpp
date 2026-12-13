#include"HEAD.hpp"

#include"ansiopen.hpp"
#include"FastIO.hpp"

#ifndef ANSI_COLOR
#define ANSI_COLOR ff4d4a
#endif


//函数声明
void pte(string s);
int isnum(string s);
string hp_add(string a, string b);
string hp_sub(string a, string b);
string hp_mul(string a, string b);
string hp_div(string a, int b);
string hp_div_hh(string a, string b);

//classes
template<class T>
class cyan_dqe{//空间较大
protected:
    cll maxsize;
    vector<T> a;
    int hp = 0, tp = 0;
    int cap = 0;

    T &dummy(){//出错时顶一下用的引用，不碰容器里的数据
        static T t;
        return t;
    }
    virtual const char *cls(){ return "cyan_dqe"; }
    void grow(){
        int n = size();
        vector<T> b;
        b.resize(cap * 2 + 32);
        int nh = ((int)b.size() - n) / 2;
        for(int i = 0; i < n; i++)b[nh + i] = a[tp + i];
        a.swap(b);
        cap = a.size();
        tp = nh;
        hp = nh + n - 1;
    }
public:

    cyan_dqe(int n = 16){
        if(n < 0){
            pte("cyanlib:Invalid size.(in class\"cyan_dqe\")");
            n = 0;
        }
        a.resize(n + 16);
        cap = a.size();
        tp = cap - 1;
        hp = tp - 1;
    }
    virtual ~cyan_dqe(){}
    bool empty(){
        return tp > hp;
    }
    void clear(){
        tp = cap - 1;
        hp = tp - 1;
    }

    virtual void pu_f(const T &num){
        if(hp >= cap - 1)grow();
        a[++hp] = num;
    }
    void pu_b(const T &num){
        if(tp <= 0)grow();
        a[--tp] = num;
    }
    virtual void po_f(){
        if(cyan_unlikely(empty())){
            pte(string("cyanlib:Empty container.(in class\"") + cls() + "\")");
            return;
        }
        hp--;
    }
    virtual void po_b(){
        if(cyan_unlikely(empty())){
            pte(string("cyanlib:Empty container.(in class\"") + cls() + "\")");
            return;
        }
        tp++;
    }

    virtual T &g_f(){
        if(cyan_unlikely(empty())){
            pte(string("cyanlib:Empty container.(in class\"") + cls() + "\")");
            return dummy();
        }
        return a[hp];
    }
    T &g_b(){
        if(cyan_unlikely(empty())){
            pte(string("cyanlib:Empty container.(in class\"") + cls() + "\")");
            return dummy();
        }
        return a[tp];
    }
    T &operator[](int i){
        if(cyan_unlikely(i < 0 || i >= size())){
            pte(string("cyanlib:Invalid index.(in class\"") + cls() + "\")");
            return dummy();
        }
        return a[hp - i];
    }
    int size(){
        return hp - tp + 1;
    }
};

template<class T>
class cyan_que : public cyan_dqe<T>{//队列
protected:
    const char *cls(){ return "cyan_que"; }
public:
    cyan_que(int n = 16) : cyan_dqe<T>(n){}
    void push(const T &num){
        this->pu_b(num);
    }
    T &front(){
        return this->g_f();
    }
    void pop(){
        this->po_f();
    }
    void pu_f(const T &){
        pte("cyanlib:Invalid call.(in class\"cyan_que\")");
    }
    void po_b(){
        pte("cyanlib:Invalid call.(in class\"cyan_que\")");
    }
};

template<class T>
class cyan_stc : public cyan_dqe<T>{//栈
protected:
    const char *cls(){ return "cyan_stc"; }
public:
    cyan_stc(int n = 16) : cyan_dqe<T>(n){}
    void push(const T &num){
        this->pu_b(num);
    }
    T &top(){
        return this->g_b();
    }
    void pop(){
        this->po_b();
    }
    void pu_f(const T &){
        pte("cyanlib:Invalid call.(in class\"cyan_stc\")");
    }
    void po_f(){
        pte("cyanlib:Invalid call.(in class\"cyan_stc\")");
    }
    T &g_f(){
        pte("cyanlib:Invalid call.(in class\"cyan_stc\")");
        return this->dummy();
    }
};

template<class T>
class c_vector{//自动扩容vector
protected:
    vector<T> v;

    T &dummy(){//出错时顶一下用的引用
        static T t;
        return t;
    }
    void grow(int i){
        int n = (int)v.size() * 2;
        if(n <= i)n = i + 1;
        v.resize(n);
    }
public:
    T &operator[](int i){
        if(cyan_unlikely(i < 0)){
            pte("cyanlib:Invalid index.(in class\"c_vector\")");
            return dummy();
        }
        if(i >= (int)v.size())grow(i);
        return v[i];
    }
    int size(){
        return (int)v.size();
    }
    void clear(){
        v.clear();
    }
};

template<class T>
class dsu {
protected:
    c_vector<int> f;
    c_vector<int> sz;
    map<T, int> m;
    vector<T> rev;
    int n_find(int x) {
        if (f[x] == x) return x;
        return f[x] = n_find(f[x]);
    }
    int get(T x) {
        auto it = m.find(x);
        if (it != m.end()) return it->second;
        int k = (int)rev.size();
        m[x] = k;
        rev.push_back(x);
        f[k] = k;
        sz[k] = 1;
        return k;
    }
public:
    T find(T x) { return rev[n_find(get(x))]; }
    bool merge(T x, T y) {
        int rx = n_find(get(x)), ry = n_find(get(y));
        if (rx == ry) return false;
        if (sz[rx] < sz[ry]) swap(rx, ry);
        f[ry] = rx;
        sz[rx] += sz[ry];
        return true;
    }
    bool same(T x, T y) {
        auto a = m.find(x), b = m.find(y);
        if (a == m.end() || b == m.end()) return false;
        return n_find(a->second) == n_find(b->second);
    }
};


//函数实现


int ran(int lo, int hi) {
    static thread_local std::mt19937 gen{std::random_device{}()};
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(gen);
}

void pte(string s) {
    #if __cplusplus < 202002L
        cout << "\x1b[1;31m" << s << "\033[0m\n";
    #else
        if constexpr (ansi_color_is_676767()){
            for (unsigned char c : s){
                cout << "\033[38;2;" << ran(0,255) << ';' << ran(0,255) << ';' << ran(0,255) << 'm' << char(c);
            }
            cout << ANSI_RESET << '\n';
        }else{
            cout << ANSI_FG_COLOR << s << ANSI_RESET << '\n';
        }
    #endif
#if IF_PRINT_ERROR_EXIT
    exit(6767001);
#endif
}

int isnum(string s){
    if(s.empty())return 0;
    if(s == "-0")return 0;
    if(s[0] == '-' && s.size() == 1)return 0;
    if(s[0] == '-')s.erase(0, 1);
    if(s[0] == '0' && s.size() > 1)return 0;
    for(char x : s)if(x < '0' || x > '9')return 0;
    return 1;
}

string hp_add(string a, string b){//高精加法

    if(!isnum(a) || !isnum(b)){//输入检查
        pte("cyanlib:Invalid input.(in function\"hp_add\")");
        return "";
    }
    bool flag = 0;
    if(a[0] == '-' && b[0] != '-'){
        a.erase(0, 1);
        return hp_sub(b, a);
    }
    if(b[0] == '-' && a[0] != '-'){
        b.erase(0, 1);
        return hp_sub(a, b);
    }
    if(a[0] == '-' && b[0] == '-'){
        flag = 1;
        a.erase(0, 1);
        b.erase(0, 1);
    }

    //实际逻辑
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    string ans;
    int t = 0;
    for (size_t i = 0; i < a.size() || i < b.size() || t; i++) {
        if (i < a.size()) t += a[i] - '0';
        if (i < b.size()) t += b[i] - '0';
        ans += t % 10 + '0';
        t /= 10;
    }
    reverse(ans.begin(), ans.end());
    if(flag)ans = "-" + ans;
    return ans;
}

string hp_sub(string a, string b){//高精减法

    if(!isnum(a) || !isnum(b)){//输入检查
        pte("cyanlib:Invalid input.(in function\"hp_sub\")");
        return "";
    }

    bool flag = 0;
    string newa = a, newb = b;
    if(a[0] == '-' && b[0] != '-'){
        a.erase(0, 1);
        return "-" + hp_add(a, b);
    }else if(b[0] == '-' && a[0] != '-'){
        b.erase(0, 1);
        return hp_add(a, b);
    }else if(a[0] == '-' && b[0] == '-'){
        return hp_sub(b.erase(0, 1), a.erase(0, 1));
    }else if(a.size() < b.size() || (a.size() == b.size() && a < b)){
        flag = 1;
        swap(newa, newb);
    }

    //实际逻辑
    reverse(newa.begin(), newa.end());
    reverse(newb.begin(), newb.end());
    string ans;
    int t = 0;
    for (size_t i = 0; i < newa.size(); i++) {
        t = newa[i] - '0' - t;
        if (i < newb.size()) t -= newb[i] - '0';
        ans += (t + 10) % 10 + '0';
        t = (t < 0) ? 1 : 0;
    }
    reverse(ans.begin(), ans.end());
    size_t p = 0;
    while (p + 1 < ans.size() && ans[p] == '0') p++;
    string re = ans.substr(p);
    if(flag){
        re = "-" + re;
    }
    return re;
}

string hp_mul(string a, string b){//高精乘法

    if(!isnum(a) || !isnum(b)){//输入检查
        pte("cyanlib:Invalid input.(in function\"hp_mul\")");
        return "";
    }

    bool flag = 0;
    if(a[0] == '-'){
        a.erase(0, 1);
        flag = !flag;
    }
    if(b[0] == '-'){
        b.erase(0, 1);
        flag = !flag;
    }

    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    vector<long long> c(a.size() + b.size(), 0);
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < b.size(); j++)
            c[i + j] += (a[i] - '0') * (b[j] - '0');
    int t = 0;
    for (size_t i = 0; i < c.size(); i++) {
        t += c[i];
        c[i] = t % 10;
        t /= 10;
    }
    while (c.size() > 1 && c.back() == 0) c.pop_back();
    string ans;
    for (int i = (int)c.size() - 1; i >= 0; i--) ans += c[i] + '0';
    if(flag && ans != "0")ans = "-" + ans;
    return ans;
}

string hp_div(string a, int b){//高精除低精

    if(!isnum(a) || b == 0){//输入检查
        pte("cyanlib:Invalid input.(in function\"hp_div\")");
        return "";
    }

    bool flag = 0;
    if(a[0] == '-'){
        a.erase(0, 1);
        flag = !flag;
    }
    if(b < 0){
        b = -b;
        flag = !flag;
    }

    //实际逻辑
    string ans;
    long long r = 0;
    for(char c : a){
        r = r * 10 + (c - '0');
        ans += char(r / b + '0');
        r %= b;
    }
    size_t p = 0;
    while (p + 1 < ans.size() && ans[p] == '0') p++;
    string re = ans.substr(p);
    if(flag && re != "0")re = "-" + re;
    return re;
}

string hp_div_hh(string a, string b){//高精除高精

    if(!isnum(a) || !isnum(b) || b == "0"){//输入检查
        pte("cyanlib:Invalid input.(in function\"hp_div_hh\")");
        return "";
    }

    auto cmp = [](string x, string y){
        if(x.size() != y.size())return x.size() < y.size() ? -1 : 1;
        if(x == y)return 0;
        return x < y ? -1 : 1;
    };
    auto diff = [](string x, string y){
        reverse(x.begin(), x.end());
        reverse(y.begin(), y.end());
        string d;
        int t = 0;
        for (size_t i = 0; i < x.size(); i++) {
            t = x[i] - '0' - t;
            if (i < y.size()) t -= y[i] - '0';
            d += (t + 10) % 10 + '0';
            t = (t < 0) ? 1 : 0;
        }
        reverse(d.begin(), d.end());
        size_t p = 0;
        while (p + 1 < d.size() && d[p] == '0') p++;
        return d.substr(p);
    };

    bool flag = 0;
    if(a[0] == '-'){
        a.erase(0, 1);
        flag = !flag;
    }
    if(b[0] == '-'){
        b.erase(0, 1);
        flag = !flag;
    }
    if(b == "0"){
        pte("cyanlib:Invalid input.(in function\"hp_div_hh\")");
        return "";
    }

    //实际逻辑
    string ans, rem;
    for(char c : a){
        rem += c;
        size_t p = 0;
        while (p + 1 < rem.size() && rem[p] == '0') p++;
        rem = rem.substr(p);
        int q = 0;
        while (cmp(rem, b) >= 0){
            rem = diff(rem, b);
            q++;
        }
        ans += q + '0';
    }
    size_t p = 0;
    while (p + 1 < ans.size() && ans[p] == '0') p++;
    string re = ans.substr(p);
    if(flag && re != "0")re = "-" + re;
    return re;
}

#include "Tree.hpp"