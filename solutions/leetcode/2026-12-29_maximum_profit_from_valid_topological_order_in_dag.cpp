#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    string line;
    getline(cin, line); // consume endline after n
    string edgesStr, scoresStr;
    getline(cin, edgesStr);
    getline(cin, scoresStr);

    // parse edges numbers
    vector<int> edgeNums;
    string token;
    for (char c : edgesStr) {
        if (c == '-' || isdigit(c)) token += c;
        else {
            if (!token.empty()) {
                edgeNums.push_back(stoi(token));
                token.clear();
            }
        }
    }
    if (!token.empty()) {
        edgeNums.push_back(stoi(token));
        token.clear();
    }
    vector<pair<int,int>> edges;
    for (size_t i = 0; i + 1 < edgeNums.size(); i += 2) {
        edges.emplace_back(edgeNums[i], edgeNums[i+1]);
    }

    // parse scores numbers
    vector<int> scores;
    for (char c : scoresStr) {
        if (c == '-' || isdigit(c)) token += c;
        else {
            if (!token.empty()) {
                scores.push_back(stoi(token));
                token.clear();
            }
        }
    }
    if (!token.empty()) {
        scores.push_back(stoi(token));
        token.clear();
    }

    vector<int> pre(n, 0);
    for (auto &e : edges) {
        int u = e.first, v = e.second;
        pre[v] |= (1 << u);
    }

    int totalMask = (1 << n) - 1;
    const long long NEG = -4e18;
    vector<long long> dp(1 << n, NEG);
    dp[0] = 0;

    for (int mask = 0; mask <= totalMask; ++mask) {
        long long cur = dp[mask];
        if (cur == NEG) continue;
        int pos = __builtin_popcount((unsigned)mask) + 1;
        int remaining = (~mask) & totalMask;
        int sub = remaining;
        while (sub) {
            int i = __builtin_ctz(sub);
            sub &= sub - 1;
            if ((pre[i] & ~mask) == 0) {
                int nmask = mask | (1 << i);
                long long val = cur + (long long)scores[i] * pos;
                if (val > dp[nmask]) dp[nmask] = val;
            }
        }
    }

    cout << dp[totalMask];
    return 0;
}