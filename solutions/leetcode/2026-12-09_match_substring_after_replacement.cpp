#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        const int ALPH = 256;
        static bool can[ALPH][ALPH];
        for (int i = 0; i < ALPH; ++i) {
            for (int j = 0; j < ALPH; ++j) can[i][j] = false;
            can[i][i] = true;
        }
        for (auto &p : mappings) {
            if (p.size() >= 2) {
                unsigned char a = p[0];
                unsigned char b = p[1];
                can[a][b] = true;
            }
        }
        int n = s.size(), m = sub.size();
        if (m > n) return false;
        for (int start = 0; start <= n - m; ++start) {
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                unsigned char need = sub[j];
                unsigned char have = s[start + j];
                if (!can[need][have]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }
        return false;
    }
};