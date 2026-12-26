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
        int tens = X / 10;
        int rem = X % 10;
        if (rem == 0) {
            cout << tens << "\n";
        } else if (rem == 5) {
            cout << tens + 1 << "\n";
        } else {
            cout << -1 << "\n";
        }
    }
    return 0;
}