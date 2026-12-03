#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int newGroup = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) group[i] = newGroup++;
        }
        int totalGroups = newGroup;
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndeg(n, 0);
        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndeg(totalGroups, 0);
        for (int i = 0; i < n; ++i) {
            for (int pre : beforeItems[i]) {
                itemAdj[pre].push_back(i);
                ++itemIndeg[i];
                if (group[pre] != group[i]) {
                    groupAdj[group[pre]].push_back(group[i]);
                    ++groupIndeg[group[i]];
                }
            }
        }
        auto topoSort = [&](int sz, const vector<vector<int>>& adj, const vector<int>& indeg) -> vector<int> {
            vector<int> indegCopy = indeg;
            queue<int> q;
            for (int i = 0; i < sz; ++i) if (indegCopy[i] == 0) q.push(i);
            vector<int> order;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                order.push_back(u);
                for (int v : adj[u]) {
                    if (--indegCopy[v] == 0) q.push(v);
                }
            }
            if ((int)order.size() != sz) return {};
            return order;
        };
        vector<int> groupOrder = topoSort(totalGroups, groupAdj, groupIndeg);
        if (groupOrder.empty()) return {};
        vector<int> itemOrder = topoSort(n, itemAdj, itemIndeg);
        if (itemOrder.empty()) return {};
        vector<vector<int>> itemsInGroup(totalGroups);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }
        vector<int> result;
        for (int gid : groupOrder) {
            for (int item : itemsInGroup[gid]) result.push_back(item);
        }
        return result;
    }
};