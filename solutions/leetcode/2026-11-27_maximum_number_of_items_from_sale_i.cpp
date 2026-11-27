#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maximumItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> factor(n), price(n);
        for (int i = 0; i < n; ++i) {
            factor[i] = items[i][0];
            price[i] = items[i][1];
        }
        vector<int> deg(n, 0);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) if (i != j) {
                if (factor[j] % factor[i] == 0) deg[i]++;
            }
        }
        const int INF_NEG = -1e9;
        vector<int> dp(budget + 1, INF_NEG);
        dp[0] = 0;
        for (int i = 0; i < n; ++i) {
            vector<int> ndp = dp;
            int p = price[i];
            int bonus = 1 + deg[i]; // first copy gives this many total copies
            for (int c = 0; c + p <= budget; ++c) {
                if (dp[c] != INF_NEG) {
                    ndp[c + p] = max(ndp[c + p], dp[c] + bonus);
                }
            }
            // unbounded additional copies (value 1 each)
            for (int c = p; c <= budget; ++c) {
                if (ndp[c - p] != INF_NEG) {
                    ndp[c] = max(ndp[c], ndp[c - p] + 1);
                }
            }
            dp.swap(ndp);
        }
        int ans = 0;
        for (int c = 0; c <= budget; ++c) ans = max(ans, dp[c]);
        return ans;
    }
};