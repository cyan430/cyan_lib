//快版：点只有 1..n，不查错，换速度
#include"HEAD.hpp"

class fast_dsu{//并查集，点只有 1..n，越界不查
protected:
    vector<int> f, sz;
public:
    fast_dsu(int n = 0){//开 n 个点
        init(n);
    }
    void init(int n){//重新开 n 个点
        f.resize(n + 1);
        sz.assign(n + 1, 1);
        for (int i = 0; i <= n; i++)f[i] = i;
    }
    int find(int x){//路径减半
        while (f[x] != x){
            f[x] = f[f[x]];
            x = f[x];
        }
        return x;
    }
    bool merge(int x, int y){//按大小合并
        int a = find(x), b = find(y);
        if (a == b)return false;
        if (sz[a] < sz[b])swap(a, b);
        f[b] = a;
        sz[a] += sz[b];
        return true;
    }
    bool same(int x, int y){//是否同一集合
        return find(x) == find(y);
    }
    int size(int x){//集合大小
        return sz[find(x)];
    }
};

class fast_tree{//有根树，点只有 1..n，边只能父→子，不查错
protected:
    vector<vector<int>> g;
    vector<int> fa, dep, sz, dfnid, preid, postid;
    int n = 0;
    int hgt = 0;
    int leafs = 0;
public:
    fast_tree(int n = 0){//开 n 个点
        init(n);
    }
    void init(int n){//重新开 n 个点
        this->n = n;
        g.assign(n + 1, {});
        fa.assign(n + 1, 0);
        dep.assign(n + 1, 0);
        sz.assign(n + 1, 1);
        dfnid.assign(n + 1, 0);
        preid.clear();
        postid.clear();
        hgt = 0;
        leafs = 0;
    }
    void addedge(int a, int b){//连一条 a -> b 的边，a 是父亲
        g[a].push_back(b);
    }
    void build(int root){//以 root 为根预处理
        fill(fa.begin(), fa.end(), 0);//重置访问标记
        vector<int> st(1, root), nx(n + 1, 0);
        fa[root] = root;
        dep[root] = 0;
        sz[root] = 1;
        hgt = 0;
        preid.clear();
        postid.clear();
        while (!st.empty()){
            int x = st.back();
            if (nx[x] == 0){//第一次到这个点
                dfnid[x] = (int)preid.size();
                preid.push_back(x);
            }
            if (nx[x] < (int)g[x].size()){
                int y = g[x][nx[x]++];
                if (fa[y] != 0)continue;//不是树时防止死循环
                fa[y] = x;
                dep[y] = dep[x] + 1;
                sz[y] = 1;
                if (dep[y] > hgt)hgt = dep[y];
                st.push_back(y);
            }else{
                st.pop_back();
                postid.push_back(x);
                if (x != root)sz[fa[x]] += sz[x];
            }
        }
        leafs = 0;
        for (int i = 1; i <= n; i++)if (g[i].empty())leafs++;
    }
    int father(int x){//取父亲，根返回自己
        return fa[x];
    }
    int depth(int x){//取深度
        return dep[x];
    }
    int subsize(int x){//取子树大小
        return sz[x];
    }
    int dfn(int x){//先序编号
        return dfnid[x];
    }
    int height(){//树高
        return hgt;
    }
    int leafcount(){//叶子数
        return leafs;
    }
    const vector<int> &preorder(){//先序序列，返回引用
        return preid;
    }
    const vector<int> &postorder(){//后序序列，返回引用
        return postid;
    }
    const vector<int> &sons(int x){//儿子表，返回引用
        return g[x];
    }
    int size(){//点数
        return n;
    }
};
