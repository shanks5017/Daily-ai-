#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while (T--) {
        int A, B;
        cin >> A >> B;
        int C = 21 - (A + B);
        if (C >= 1 && C <= 10) cout << C;
        else cout << -1;
        if (T) cout << '\n';
    }
    return 0;
}