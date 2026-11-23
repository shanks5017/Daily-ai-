#include <bits/stdc++.h>
#include <boost/multiprecision/cpp_int.hpp>
using namespace std;
using boost::multiprecision::cpp_int;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if(!(cin >> t)) return 0;
    vector<cpp_int> fact(101);
    fact[0] = 1;
    for(int i = 1; i <= 100; ++i) fact[i] = fact[i-1] * i;
    while(t--) {
        int n;
        cin >> n;
        cout << fact[n] << '\n';
    }
    return 0;
}