#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();
        unordered_map<long long, vector<pair<long long,int>>> adj;
        unordered_map<long long,int> outDeg, inDeg;
        adj.reserve(n*2);
        outDeg.reserve(n*2);
        inDeg.reserve(n*2);
        for (int i = 0; i < n; ++i) {
            long long u = pairs[i][0];
            long long v = pairs[i][1];
            adj[u].push_back({v,i});
            ++outDeg[u];
            ++inDeg[v];
        }
        long long start = -1;
        for (auto &p : outDeg) {
            long long node = p.first;
            int outc = p.second;
            int inc = inDeg[node];
            if (outc - inc == 1) {
                start = node;
                break;
            }
        }
        if (start == -1) {
            // no special start, pick any node with outgoing edge
            start = pairs[0][0];
        }
        struct Item { long long node; int edgeIdx; };
        vector<int> revEdges;
        revEdges.reserve(n);
        vector<Item> stack;
        stack.reserve(n+1);
        stack.push_back({start,-1});
        while (!stack.empty()) {
            long long u = stack.back().node;
            auto &vec = adj[u];
            if (!vec.empty()) {
                auto [v, idx] = vec.back();
                vec.pop_back();
                stack.push_back({v, idx});
            } else {
                int eIdx = stack.back().edgeIdx;
                stack.pop_back();
                if (eIdx != -1) revEdges.push_back(eIdx);
            }
        }
        reverse(revEdges.begin(), revEdges.end());
        vector<vector<int>> ans;
        ans.reserve(n);
        for (int idx : revEdges) ans.push_back(pairs[idx]);
        return ans;
    }
};