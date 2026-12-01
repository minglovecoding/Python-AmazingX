#include<bits/stdc++.h>
using namespace std;
int main(){
    freopen("revegetate.in","r",stdin);
    freopen("revegetate.out","w",stdout);
    int n,m;
    cin>>n>>m;

    vector<vector<int>>adj(n+1);
    vector<int>color(n+1,0);
    //建边
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    //标记扫描法
    //不能与领接结点一样
    for(int i=1;i<=n;i++){
        bool flag[5]={};//标记领接结点值
        for(int k:adj[i]) flag[color[k]]=true;
        for(int j=1;j<=4;j++){
            if(!flag[j]){
                color[i]=j;
                break;
            }
        }
    }
    //打印
    for(int i=1;i<=n;i++) cout<<color[i];
    cout<<"\n";
    return 0;
}