#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long X, Y;
    if (!(cin >> X >> Y)) return 0;
    long long result = X - Y / 2;
    cout << result << "\n";
    return 0;
}