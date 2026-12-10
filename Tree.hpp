#include"HEAD.hpp"

template<class T>
class Tree{
protected:
    vector<vector<int>> v;
    map<T, int> ys;
    vector<T> rev;
    int last = 0;
public:
    void push(T wp){
        ys[wp] = last;
        rev.push_back(wp);
        v.push_back({});
        last++;
    }
    void pushedge(T a, T b){
        if (ys.find(a) == ys.end() || ys.find(b) == ys.end()){
            pte("cyanlib:The passed-in value (node) does not exist. (in function \"pushedge\" of class \"Tree\")");
            return;
        }
        v[ys[a]].push_back(ys[b]);
    }
    vector<T> getson(T wp){
        if (ys.find(wp) == ys.end()){
            pte("cyanlib:The passed-in value (node) does not exist. (in function \"getson\" of class \"Tree\")");
            return {};
        } 
        vector<T> re;
        for (int i : v[ys[wp]])re.push_back(rev[i]);
        return re;
    }
};