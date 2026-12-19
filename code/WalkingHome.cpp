//1.DFS+剪枝
#include <bits/stdc++.h>
using namespace std; 
vector<string>mp;
int ans;
int n,k;

void dfs(int x,int y,int direction,int cnt){
    if(x>=n||y>=n||cnt>k) return;
    if(x==n-1&&y==n-1){
        ans++;
        return;
    }
    /*
    if(cnt==k){
        if(direction==0&&x!=n-1) return;
        if(direction==1&&y!=n-1) return;
    }*/
    if(mp[x][y]=='H') return;
    //往下走
    dfs(x+1,y,1,cnt+(direction==0));
    //往右走
    dfs(x,y+1,0,cnt+(direction==1));
}

void solve(){
    dfs(0,0,-1,0);
    cout<<ans<<endl;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin>>T;
    while(T--){
        ans=0;
        cin>>n>>k;
        mp.resize(n);
        for(auto &x:mp) cin>>x;
        solve();
    }
    return 0;
}