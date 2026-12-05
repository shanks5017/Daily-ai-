#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string removeAdjacent(string s) {
        string st;
        st.reserve(s.size());
        auto consecutive = [](char a, char b) {
            int d = abs(a - b);
            return d == 1 || d == 25;
        };
        for (char c : s) {
            if (!st.empty() && consecutive(st.back(), c)) {
                st.pop_back();
            } else {
                st.push_back(c);
            }
        }
        return st;
    }
};