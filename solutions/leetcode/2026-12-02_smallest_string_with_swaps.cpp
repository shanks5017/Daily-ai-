#include <bits/stdc++.h>
using namespace std;

class DSU {
public:
    vector<int> parent, rankv;
    DSU(int n): parent(n), rankv(n,0) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x]==x) return x;
        return parent[x]=find(parent[x]);
    }
    void unite(int a, int b) {
        a=find(a); b=find(b);
        if (a==b) return;
        if (rankv[a]<rankv[b]) swap(a,b);
        parent[b]=a;
        if (rankv[a]==rankv[b]) rankv[a]++;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);
        for (auto &p: pairs) {
            dsu.unite(p[0], p[1]);
        }
        unordered_map<int, vector<int>> groups;
        groups.reserve(n*2);
        for (int i=0;i<n;++i) {
            groups[dsu.find(i)].push_back(i);
        }
        string res = s;
        for (auto &kv: groups) {
            auto &indices = kv.second;
            string chars;
            chars.reserve(indices.size());
            for (int idx: indices) chars.push_back(s[idx]);
            sort(chars.begin(), chars.end());
            sort(indices.begin(), indices.end());
            for (size_t i=0;i<indices.size();++i) {
                res[indices[i]] = chars[i];
            }
        }
        return res;
    }
};