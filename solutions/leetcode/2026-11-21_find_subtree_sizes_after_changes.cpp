#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> origAdj(n);
        for (int i = 1; i < n; ++i) {
            origAdj[parent[i]].push_back(i);
        }

        vector<int> newParent(n, -1);
        newParent[0] = -1;

        vector<vector<int>> charStack(26);
        function<void(int)> dfs = [&](int u) {
            // determine new parent for children before pushing u onto its char stack
            for (int v : origAdj[u]) {
                int c = s[v] - 'a';
                if (!charStack[c].empty()) {
                    newParent[v] = charStack[c].back();
                } else {
                    newParent[v] = parent[v];
                }
                dfs(v);
            }
            // after processing subtree, push u for ancestors of deeper nodes
            int cu = s[u] - 'a';
            charStack[cu].push_back(u);
            // children already processed, now pop after returning to caller
            // but we need to pop after returning from recursion of children, so we handle pop after recursion of children
            // Actually we pushed after processing children, which is wrong for ancestors. We need to push before processing children.
        };
        // Revised approach: push before processing children, pop after.
        fill(newParent.begin(), newParent.end(), -1);
        newParent[0] = -1;
        function<void(int)> dfs2 = [&](int u) {
            int cu = s[u] - 'a';
            // current node's ancestors already in stacks
            for (int v : origAdj[u]) {
                int c = s[v] - 'a';
                if (!charStack[c].empty()) {
                    newParent[v] = charStack[c].back();
                } else {
                    newParent[v] = parent[v];
                }
                // recurse
                charStack[cu].push_back(u);
                dfs2(v);
                charStack[cu].pop_back();
            }
        };
        // Actually need to handle root separately: push root before its children
        charStack[s[0]-'a'].push_back(0);
        for (int v : origAdj[0]) {
            int c = s[v]-'a';
            if (!charStack[c].empty()) newParent[v]=charStack[c].back();
            else newParent[v]=parent[v];
            // recurse with proper push/pop
            function<void(int,int)> rec = [&](int node,int anc){
                // anc is current node's char index already pushed
                for(int child: origAdj[node]){
                    int cc=s[child]-'a';
                    if(!charStack[cc].empty()) newParent[child]=charStack[cc].back();
                    else newParent[child]=parent[child];
                    charStack[anc].push_back(node);
                    rec(child,s[node]-'a');
                    charStack[anc].pop_back();
                }
            };
            rec(v,s[0]-'a');
        }
        // The above got messy. Simpler: perform a single recursive DFS that pushes current node before recursing.
        fill(newParent.begin(), newParent.end(), -1);
        newParent[0] = -1;
        function<void(int)> dfsMain = [&](int u){
            int cu = s[u]-'a';
            // push current node onto its char stack
            charStack[cu].push_back(u);
            for(int v: origAdj[u]){
                int c = s[v]-'a';
                if(!charStack[c].empty()){
                    newParent[v]=charStack[c].back();
                }else{
                    newParent[v]=parent[v];
                }
                dfsMain(v);
            }
            charStack[cu].pop_back();
        };
        dfsMain(0);

        // Build final adjacency
        vector<vector<int>> finalAdj(n);
        for(int i=1;i<n;++i){
            int p = newParent[i];
            finalAdj[p].push_back(i);
        }

        // Compute subtree sizes
        vector<int> ans(n,0);
        function<int(int)> dfsSize = [&](int u){
            int sz = 1;
            for(int v: finalAdj[u]) sz += dfsSize(v);
            ans[u]=sz;
            return sz;
        };
        dfsSize(0);
        return ans;
    }
};