#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        vector<char> bucket(n, 0);
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            if (hamsters[i] != 'H') continue;
            // already fed?
            if ((i > 0 && bucket[i-1]) || (i+1 < n && bucket[i+1])) continue;
            // try place at right
            if (i+1 < n && hamsters[i+1] == '.' && !bucket[i+1]) {
                bucket[i+1] = 1;
                ++ans;
            } else if (i-1 >= 0 && hamsters[i-1] == '.' && !bucket[i-1]) {
                bucket[i-1] = 1;
                ++ans;
            } else {
                // maybe neighbor already has bucket placed earlier
                if ((i > 0 && bucket[i-1]) || (i+1 < n && bucket[i+1])) continue;
                return -1;
            }
        }
        return ans;
    }
};