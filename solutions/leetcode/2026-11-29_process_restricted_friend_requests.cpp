#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    struct DSU {
        vector<int> p, r;
        DSU(int n): p(n), r(n,0) { iota(p.begin(), p.end(), 0); }
        int find(int x){ return p[x]==x?x:p[x]=find(p[x]); }
        void unite(int a,int b){
            a=find(a); b=find(b);
            if(a==b) return;
            if(r[a]<r[b]) swap(a,b);
            p[b]=a;
            if(r[a]==r[b]) r[a]++;
        }
    };
    
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool> ans;
        for (auto &req : requests) {
            int u = req[0], v = req[1];
            int pu = dsu.find(u), pv = dsu.find(v);
            bool ok = true;
            if (pu != pv) {
                for (auto &res : restrictions) {
                    int x = res[0], y = res[1];
                    int px = dsu.find(x), py = dsu.find(y);
                    if ((px == pu && py == pv) || (px == pv && py == pu)) {
                        ok = false;
                        break;
                    }
                }
            }
            ans.push_back(ok);
            if (ok) dsu.unite(pu, pv);
        }
        return ans;
    }
};