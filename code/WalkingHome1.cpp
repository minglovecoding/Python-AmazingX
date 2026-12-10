//1.定义四维记忆化数组memo
//2.DFS搜索，遇到已经计算的状态直接返回
//3.分别向右和向下搜索，记录并返回结果
//4.输出两种初始方向产生的路径数量之和
#include <bits/stdc++.h>
using namespace std;
vector<string> mp;
int n,k;
int memo[55][55][2][4];

int dfs(int x,int y,int direction,int cnt){
    if(x>=n||y>=n||cnt>k) return 0;
    if(mp[x][y]=='H') return 0;
    if(x==n-1&&y==n-1) return 1;
    if(memo[x][y][direction][cnt]!=-1){
        return memo[x][y][direction][cnt];
    }
    
    int res=0;
    res+=dfs(x,y+1,0,cnt+(direction==1));
    res+=dfs(x+1,y,1,cnt+(direction==0));
    return memo[x][y][direction][cnt]=res;
}
void solve(){
    memset(memo,-1,sizeof(memo));

    int ans=dfs(0,1,0,0)+dfs(1,0,1,0);
    cout<<ans<<endl;
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--){
        cin>>n>>k;
        mp.resize(n);
        for(auto &x:mp) cin>>x;
        solve();
    }
    return 0;
}