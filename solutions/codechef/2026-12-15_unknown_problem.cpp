#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while (T--) {
        int X;
        cin >> X;
        if (X % 5 != 0) {
            cout << -1 << '\n';
            continue;
        }
        int tens = X / 10;
        int rem = X % 10;
        int ans = tens + (rem ? 1 : 0);
        cout << ans << '\n';
    }
    return 0;
}