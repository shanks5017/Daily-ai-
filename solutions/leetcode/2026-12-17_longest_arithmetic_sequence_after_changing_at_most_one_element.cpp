#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestArithSeqAfterChange(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;
        vector<int> L(n), R(n);
        vector<long long> diffL(n), diffR(n);
        L[0] = 1;
        diffL[0] = 0;
        L[1] = 2;
        diffL[1] = (long long)nums[1] - nums[0];
        for (int i = 2; i < n; ++i) {
            diffL[i] = (long long)nums[i] - nums[i-1];
            if (diffL[i] == diffL[i-1]) L[i] = L[i-1] + 1;
            else L[i] = 2;
        }
        R[n-1] = 1;
        diffR[n-1] = 0;
        R[n-2] = 2;
        diffR[n-2] = (long long)nums[n-1] - nums[n-2];
        for (int i = n-3; i >= 0; --i) {
            diffR[i] = (long long)nums[i+1] - nums[i];
            if (diffR[i] == diffR[i+1]) R[i] = R[i+1] + 1;
            else R[i] = 2;
        }
        int ans = 1;
        for (int i = 0; i < n; ++i) ans = max(ans, L[i]); // without change
        
        for (int i = 0; i < n; ++i) {
            // change nums[i] to extend left side
            if (i > 0) ans = max(ans, L[i-1] + 1);
            // extend right side
            if (i + 1 < n) ans = max(ans, R[i+1] + 1);
            // join both sides
            if (i > 0 && i + 1 < n) {
                long long diff = (long long)nums[i+1] - nums[i-1];
                if (diff % 2 == 0) {
                    long long d = diff / 2;
                    int left_len = 1;
                    if (i-1 >= 1 && diffL[i-1] == d) left_len = L[i-1];
                    int right_len = 1;
                    if (i+1 <= n-2 && diffR[i+1] == d) right_len = R[i+1];
                    ans = max(ans, left_len + 1 + right_len);
                }
            }
        }
        if (ans > n) ans = n;
        return ans;
    }
};