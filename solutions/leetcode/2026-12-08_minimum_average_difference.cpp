#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long> pref(n);
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += nums[i];
            pref[i] = sum;
        }
        long long total = sum;
        long long bestDiff = LLONG_MAX;
        int bestIdx = 0;
        for (int i = 0; i < n; ++i) {
            long long leftAvg = pref[i] / (i + 1);
            long long rightAvg = 0;
            int rightCnt = n - i - 1;
            if (rightCnt > 0) {
                long long rightSum = total - pref[i];
                rightAvg = rightSum / rightCnt;
            }
            long long diff = llabs(leftAvg - rightAvg);
            if (diff < bestDiff) {
                bestDiff = diff;
                bestIdx = i;
            }
        }
        return bestIdx;
    }
};