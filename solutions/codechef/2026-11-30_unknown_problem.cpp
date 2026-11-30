#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while (T--) {
        int N, M;
        cin >> N >> M;
        int need_left = max(0, N - M);
        int ans = N + need_left; // N right shoes + needed left shoes
        cout << ans;
        if (T) cout << '\n';
    }
    return 0;
}