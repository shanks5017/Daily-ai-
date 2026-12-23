#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long appealSum(const string& s) {
        int n = s.size();
        vector<int> nextPos(n);
        const int INF = n;
        array<int,26> nextIdx;
        nextIdx.fill(INF);
        for (int i = n - 1; i >= 0; --i) {
            int c = s[i] - 'a';
            nextPos[i] = nextIdx[c];
            nextIdx[c] = i;
        }
        array<int,26> prevIdx;
        prevIdx.fill(-1);
        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            int prev = prevIdx[c];
            long long left = i - prev;
            long long right = nextPos[i] - i;
            ans += left * right;
            prevIdx[c] = i;
        }
        return ans;
    }
};