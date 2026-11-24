#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        const int primes[4] = {2,3,5,7};
        int n = nums.size();
        vector<array<int,4>> expv(n);
        for (int i = 0; i < n; ++i) {
            int x = nums[i];
            for (int k = 0; k < 4; ++k) {
                int p = primes[k];
                int cnt = 0;
                while (x % p == 0) {
                    x /= p;
                    ++cnt;
                }
                expv[i][k] = cnt;
            }
        }
        int best = 0;
        for (int i = 0; i < n; ++i) {
            long long sum[4] = {0,0,0,0};
            int mn[4];
            int mx[4];
            int cnt[4];
            for (int k = 0; k < 4; ++k) {
                mn[k] = INT_MAX;
                mx[k] = 0;
                cnt[k] = 0;
            }
            for (int j = i; j < n; ++j) {
                for (int k = 0; k < 4; ++k) {
                    int e = expv[j][k];
                    if (e > 0) {
                        ++cnt[k];
                        sum[k] += e;
                        mn[k] = min(mn[k], e);
                        mx[k] = max(mx[k], e);
                    }
                }
                bool ok = true;
                for (int k = 0; k < 4; ++k) {
                    if (cnt[k] == 0) continue;
                    if (sum[k] != (long long)mn[k] + mx[k]) {
                        ok = false;
                        break;
                    }
                }
                if (ok) best = max(best, j - i + 1);
            }
        }
        return best;
    }
};