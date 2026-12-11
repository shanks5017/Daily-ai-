#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    while (T--) {
        long long N, A, B;
        cin >> N >> A >> B;
        int rounds = 0;
        while (N > 1) {
            N >>= 1;
            ++rounds;
        }
        long long total = rounds * A + (rounds > 0 ? (rounds - 1) * B : 0);
        cout << total << '\n';
    }
    return 0;
}