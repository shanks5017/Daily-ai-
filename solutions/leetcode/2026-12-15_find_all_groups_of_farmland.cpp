#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> res;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (land[i][j] == 1) {
                    int c = j;
                    while (c + 1 < n && land[i][c + 1] == 1) ++c;
                    int r = i;
                    bool ok = true;
                    while (r + 1 < m) {
                        for (int col = j; col <= c; ++col) {
                            if (land[r + 1][col] != 1) { ok = false; break; }
                        }
                        if (!ok) break;
                        ++r;
                    }
                    // mark visited
                    for (int row = i; row <= r; ++row)
                        for (int col = j; col <= c; ++col)
                            land[row][col] = 0;
                    res.push_back({i, j, r, c});
                }
            }
        }
        return res;
    }
};