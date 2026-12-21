#include <bits/stdc++.h>
using namespace std;

struct State {
    int i, j, diff;
    bool operator==(const State& other) const {
        return i==other.i && j==other.j && diff==other.diff;
    }
};

struct StateHash {
    size_t operator()(State const& s) const noexcept {
        return ((size_t)s.i<<32) ^ ((size_t)s.j<<16) ^ (size_t)(s.diff+200000);
    }
};

class Solution {
public:
    string s1, s2;
    int n1, n2;
    unordered_set<State, StateHash> memo;
    
    vector<pair<int,int>> numbers(const string& s, int pos){
        vector<pair<int,int>> res;
        int maxLen = min(3, (int)s.size()-pos);
        int val = 0;
        for(int l=1;l<=maxLen;++l){
            if(!isdigit(s[pos+l-1])) break;
            val = val*10 + (s[pos+l-1]-'0');
            if(val==0) continue; // lengths are positive, digits are 1-9 only per constraints
            res.push_back({l,val});
        }
        return res;
    }
    
    bool dfs(int i, int j, int diff){
        State st{i,j,diff};
        if(memo.count(st)) return false;
        if(i==n1 && j==n2) return diff==0;
        // handle pending diff
        if(diff>0){
            // need to consume from s2
            if(j<n2 && isalpha(s2[j])){
                if(dfs(i, j+1, diff-1)) return true;
            }
            if(j<n2 && isdigit(s2[j])){
                for(auto [len,val]: numbers(s2,j)){
                    if(dfs(i, j+len, diff - val)) return true;
                }
            }
            memo.insert(st);
            return false;
        }
        if(diff<0){
            // need to consume from s1
            if(i<n1 && isalpha(s1[i])){
                if(dfs(i+1, j, diff+1)) return true;
            }
            if(i<n1 && isdigit(s1[i])){
                for(auto [len,val]: numbers(s1,i)){
                    if(dfs(i+len, j, diff + val)) return true;
                }
            }
            memo.insert(st);
            return false;
        }
        // diff == 0
        // both sides need to match
        // both letters
        if(i<n1 && j<n2 && isalpha(s1[i]) && isalpha(s2[j])){
            if(s1[i]==s2[j]){
                if(dfs(i+1,j+1,0)) return true;
            }
        }
        // s1 letter, s2 number
        if(i<n1 && isalpha(s1[i]) && j<n2 && isdigit(s2[j])){
            for(auto [len,val]: numbers(s2,j)){
                int newDiff = -(val-1);
                if(dfs(i+1, j+len, newDiff)) return true;
            }
        }
        // s1 number, s2 letter
        if(i<n1 && isdigit(s1[i]) && j<n2 && isalpha(s2[j])){
            for(auto [len,val]: numbers(s1,i)){
                int newDiff = val-1;
                if(dfs(i+len, j+1, newDiff)) return true;
            }
        }
        // both numbers
        if(i<n1 && j<n2 && isdigit(s1[i]) && isdigit(s2[j])){
            for(auto [len1,val1]: numbers(s1,i)){
                for(auto [len2,val2]: numbers(s2,j)){
                    int newDiff = val1 - val2;
                    if(dfs(i+len1, j+len2, newDiff)) return true;
                }
            }
        }
        memo.insert(st);
        return false;
    }
    
    bool possiblyEquals(string _s1, string _s2) {
        s1=_s1; s2=_s2;
        n1=s1.size(); n2=s2.size();
        memo.clear();
        return dfs(0,0,0);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s1,s2;
    if(!(cin>>s1>>s2)) return 0;
    Solution sol;
    cout<<(sol.possiblyEquals(s1,s2)?"true":"false");
    return 0;
}