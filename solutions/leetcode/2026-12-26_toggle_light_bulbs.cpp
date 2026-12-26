#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> toggleBulbs(vector<int>& bulbs) {
        bool on[101] = {false};
        for (int b : bulbs) {
            if (b >= 1 && b <= 100) on[b] = !on[b];
        }
        vector<int> res;
        for (int i = 1; i <= 100; ++i) {
            if (on[i]) res.push_back(i);
        }
        return res;
    }
};