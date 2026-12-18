#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long m, b;
    Line(long long _m=0, long long _b= (1LL<<62)) : m(_m), b(_b) {}
    long long get(long long x) const { return m*x + b; }
};

struct LiChao {
    struct Node {
        Line line;
        Node *l, *r;
        Node(const Line& ln): line(ln), l(nullptr), r(nullptr) {}
    };
    long long X_MIN, X_MAX;
    Node* root;
    LiChao(long long _minX, long long _maxX): X_MIN(_minX), X_MAX(_maxX), root(nullptr) {}
    void addLine(Line nw){ insert(root, X_MIN, X_MAX, nw); }
    long long query(long long x){ return query(root, X_MIN, X_MAX, x); }
private:
    void insert(Node* &node, long long l, long long r, Line nw){
        if(!node){ node = new Node(nw); return; }
        long long mid = (l+r)>>1;
        bool left = nw.get(l) < node->line.get(l);
        bool m = nw.get(mid) < node->line.get(mid);
        if(m){
            swap(nw, node->line);
        }
        if(r - l == 0) return;
        if(left != m){
            insert(node->l, l, mid, nw);
        }else{
            insert(node->r, mid+1, r, nw);
        }
    }
    long long query(Node* node, long long l, long long r, long long x){
        if(!node) return (1LL<<62);
        long long cur = node->line.get(x);
        if(l==r) return cur;
        long long mid = (l+r)>>1;
        if(x<=mid) return min(cur, query(node->l, l, mid, x));
        else return min(cur, query(node->r, mid+1, r, x));
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> nums, cost;
    int n;
    // Read input as per problem statement format (custom)
    // Since LeetCode style, we will read from stdin three lines:
    // first line: nums array like [3,1,4] or space separated?
    // For simplicity, assume space separated integers per line.
    // We'll read until EOF.
    string line;
    if(!getline(cin,line)) return 0;
    stringstream ss1(line);
    int val;
    while(ss1>>val) nums.push_back(val);
    if(!getline(cin,line)) return 0;
    stringstream ss2(line);
    while(ss2>>val) cost.push_back(val);
    if(!getline(cin,line)) return 0;
    int k = stoi(line);
    n = nums.size();
    vector<long long> S(n), C(n);
    for(int i=0;i<n;i++){
        S[i] = nums[i] + (i?S[i-1]:0);
        C[i] = cost[i] + (i?C[i-1]:0);
    }
    const long long INF = (1LL<<60);
    vector<vector<long long>> dp(n, vector<long long>(n+1, INF));
    long long maxX = S.back() + 1LL*k*n + 5;
    for(int cnt=1; cnt<=n; ++cnt){
        LiChao lichao(0, maxX);
        // base line for empty prefix when cnt==1
        if(cnt==1){
            lichao.addLine(Line(0,0)); // m = -C[-1]=0, b=0
        }
        for(int i=0;i<n;i++){
            if(i>0 && dp[i-1][cnt-1]!=INF){
                long long m = -C[i-1];
                long long b = dp[i-1][cnt-1];
                lichao.addLine(Line(m,b));
            }
            long long x = S[i] + 1LL*k*cnt;
            long long best = lichao.query(x);
            if(best!= (1LL<<62)){
                dp[i][cnt] = (S[i] + 1LL*k*cnt) * C[i] + best;
            }
        }
    }
    long long ans = INF;
    for(int cnt=1; cnt<=n; ++cnt) ans = min(ans, dp[n-1][cnt]);
    cout<<ans<<"\n";
    return 0;
}