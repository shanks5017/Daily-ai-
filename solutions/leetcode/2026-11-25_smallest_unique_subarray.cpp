#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> sa(n), rnk(n), tmp(n);
        for (int i = 0; i < n; ++i) {
            sa[i] = i;
            rnk[i] = nums[i];
        }
        for (int k = 1; k < n; k <<= 1) {
            auto cmp = [&](int i, int j) {
                if (rnk[i] != rnk[j]) return rnk[i] < rnk[j];
                int ri = i + k < n ? rnk[i + k] : -1;
                int rj = j + k < n ? rnk[j + k] : -1;
                return ri < rj;
            };
            sort(sa.begin(), sa.end(), cmp);
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; ++i) {
                tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
            }
            rnk = tmp;
            if (rnk[sa[n - 1]] == n - 1) break;
        }
        // Kasai LCP
        vector<int> lcp(n);
        int h = 0;
        for (int i = 0; i < n; ++i) {
            int pos = rnk[i];
            if (pos > 0) {
                int j = sa[pos - 1];
                while (i + h < n && j + h < n && nums[i + h] == nums[j + h]) ++h;
                lcp[pos] = h;
                if (h) --h;
            } else {
                lcp[pos] = 0;
            }
        }
        int ans = n;
        for (int i = 0; i < n; ++i) {
            int left = (i == 0) ? 0 : lcp[i];
            int right = (i == n - 1) ? 0 : lcp[i + 1];
            int cand = max(left, right) + 1;
            int maxlen = n - sa[i];
            if (cand <= maxlen) ans = min(ans, cand);
        }
        return ans;
    }
};