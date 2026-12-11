#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isPossible(string s, string t) {
        int n = s.size(), m = t.size();
        const int INF = m; // sentinel for impossible prefix match
        vector<int> pref(n, INF), suff(n, -1);
        
        // prefix matches
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) ++j;
            if (j == m) {
                // remaining pref stay INF
                break;
            }
            pref[i] = j;
            ++j;
        }
        // suffix matches
        j = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) --j;
            if (j < 0) {
                // remaining suff stay -1
                break;
            }
            suff[i] = j;
            --j;
        }
        // no replacement needed
        if (pref[n - 1] != INF) return true;
        // try replacing each position
        for (int i = 0; i < n; ++i) {
            int prefPrev = (i == 0 ? -1 : pref[i - 1]);
            int suffNext = (i == n - 1 ? m : suff[i + 1]);
            if (prefPrev == INF || suffNext == -1) continue;
            if (prefPrev + 1 < suffNext) return true;
        }
        return false;
    }
};