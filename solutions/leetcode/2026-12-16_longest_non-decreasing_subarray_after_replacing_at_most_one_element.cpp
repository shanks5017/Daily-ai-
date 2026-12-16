#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<long long> nums;
    long long x;
    // Read input as a list like [1,2,3]
    string s;
    if(!(cin>>s)) return 0;
    // Remove possible brackets and commas
    string numStr;
    for(char c: s){
        if(c=='['||c==']'||c==','){
            if(!numStr.empty()){
                nums.push_back(stoll(numStr));
                numStr.clear();
            }
        }else{
            numStr.push_back(c);
        }
    }
    if(!numStr.empty()){
        nums.push_back(stoll(numStr));
    }
    int n = nums.size();
    if(n==0){
        cout<<0;
        return 0;
    }
    vector<int> left(n), right(n);
    left[0]=1;
    for(int i=1;i<n;i++){
        if(nums[i]>=nums[i-1]) left[i]=left[i-1]+1;
        else left[i]=1;
    }
    right[n-1]=1;
    for(int i=n-2;i>=0;i--){
        if(nums[i]<=nums[i+1]) right[i]=right[i+1]+1;
        else right[i]=1;
    }
    int ans=1;
    for(int i=0;i<n;i++) ans=max(ans,left[i]); // no replacement
    // replace first element
    if(n>=2) ans=max(ans,1+right[1]);
    // replace last element
    if(n>=2) ans=max(ans,left[n-2]+1);
    for(int i=1;i<=n-2;i++){
        // replace nums[i]
        if(nums[i-1]<=nums[i+1]){
            ans=max(ans,left[i-1]+1+right[i+1]);
        }else{
            ans=max(ans,left[i-1]+1);
            ans=max(ans,1+right[i+1]);
        }
    }
    ans=min(ans,n);
    cout<<ans;
    return 0;
}