#include"HEAD.hpp"

template<class T>
class Tree{
protected:
    vector<vector<int>> v;
    map<T, int> ys;
    vector<T> rev;
    int last = 0;

    vector<int> fa, dep, sz, dfnid, preid, postid;
    int hgt = -1;
    int leafs = 0;
    bool built = false;

    T &dummy(){//出错时顶一下用的引用
        static T t;
        return t;
    }
    void err(string s, string fn){//报错
        pte("cyanlib:" + s + " (in function \"" + fn + "\" of class \"Tree\")");
    }
    bool need(string fn){
        if (built)return true;
        err("The tree has not been built.", fn);
        return false;
    }
public:
    void push(T wp){//push一个点
        ys[wp] = last;
        rev.push_back(wp);
        v.push_back({});
        last++;
        built = false;
    }
    void pushedge(T a, T b){//连一条 a -> b 的边
        if (ys.find(a) == ys.end() || ys.find(b) == ys.end()){
            pte("cyanlib:The passed-in value (node) does not exist. (in function \"pushedge\" of class \"Tree\")");
            return;
        }
        v[ys[a]].push_back(ys[b]);
        built = false;
    }
    vector<T> getson(T wp){//取儿子
        if (ys.find(wp) == ys.end()){
            pte("cyanlib:The passed-in value (node) does not exist. (in function \"getson\" of class \"Tree\")");
            return {};
        } 
        vector<T> re;
        for (int i : v[ys[wp]])re.push_back(rev[i]);
        return re;
    }
    void clear(){//清空
        v.clear();
        ys.clear();
        rev.clear();
        last = 0;
        fa.clear();
        dep.clear();
        sz.clear();
        dfnid.clear();
        preid.clear();
        postid.clear();
        hgt = -1;
        leafs = 0;
        built = false;
    }
    int size(){//节点数
        return last;
    }
    bool empty(){//判空
        return ys.empty();
    }
    bool has(T a){//查点是否存在
        return ys.find(a) != ys.end();
    }
    void build(T root){//以 root 为根预处理
        built = false;
        auto it = ys.find(root);
        if (it == ys.end()){
            err("The passed-in value (node) does not exist.", "build");
            return;
        }
        int R = it->second, n = last;
        fa.assign(n, -1);
        dep.assign(n, 0);
        sz.assign(n, 1);
        dfnid.assign(n, -1);
        preid.clear();
        postid.clear();
        hgt = 0;
        leafs = 0;

        //实际逻辑
        vector<int> st(1, R), nx(n, 0);
        fa[R] = R;
        bool bad = false;
        while (!st.empty()){
            int x = st.back();
            if (nx[x] == 0){
                dfnid[x] = (int)preid.size();
                preid.push_back(x);
            }
            if (nx[x] < (int)v[x].size()){
                int y = v[x][nx[x]++];
                if (fa[y] != -1){
                    bad = true;
                    continue;
                }
                fa[y] = x;
                dep[y] = dep[x] + 1;
                if (dep[y] > hgt)hgt = dep[y];
                st.push_back(y);
            }else{
                st.pop_back();
                postid.push_back(x);
                if (x != R)sz[fa[x]] += sz[x];
            }
        }
        if (bad){
            err("The input is not a tree (multiple parents or cycle).", "build");
            return;
        }
        if ((int)preid.size() != n){
            err("The input is not a tree (disconnected).", "build");
            return;
        }
        for (int i = 0; i < n; i++)if (v[i].empty())leafs++;
        built = true;
    }
    T father(T x){//找爹
        if (!need("father"))return dummy();
        auto it = ys.find(x);
        if (it == ys.end()){
            err("The passed-in value (node) does not exist.", "father");
            return dummy();
        }
        return rev[fa[it->second]];
    }
    int depth(T x){//取深度
        if (!need("depth"))return -1;
        auto it = ys.find(x);
        if (it == ys.end()){
            err("The passed-in value (node) does not exist.", "depth");
            return -1;
        }
        return dep[it->second];
    }
    int subsize(T x){//取子树大小
        if (!need("subsize"))return -1;
        auto it = ys.find(x);
        if (it == ys.end()){
            err("The passed-in value (node) does not exist.", "subsize");
            return -1;
        }
        return sz[it->second];
    }
    int height(){//树高
        if (!need("height"))return -1;
        return hgt;
    }
    int leafcount(){//叶子数
        if (!need("leafcount"))return -1;
        return leafs;
    }
    int dfn(T x){//先序编号
        if (!need("dfn"))return -1;
        auto it = ys.find(x);
        if (it == ys.end()){
            err("The passed-in value (node) does not exist.", "dfn");
            return -1;
        }
        return dfnid[it->second];
    }
    vector<T> preorder(){//先序序列
        if (!need("preorder"))return {};
        vector<T> re;
        for (int i : preid)re.push_back(rev[i]);
        return re;
    }
    vector<T> postorder(){//后序序列
        if (!need("postorder"))return {};
        vector<T> re;
        for (int i : postid)re.push_back(rev[i]);
        return re;
    }
};
