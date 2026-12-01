//1.用邻接表建图
//2.从1到N依次对草地赋值
//3.选择草地类型时先遍历邻接表草地类型，再选择最小未使用类型
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    freopen("revegetate.in","r",stdin);
    freopen("revegetate.out","w",stdout);

    int n,m;
    cin>>n>>m;
    vector<vector<int>>adj(n+1);
    vector<int>color(n+1,0);

    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        bool flag[5]={};
        for(int v:adj[i]) flag[color[v]]=true;
        for(int j=1;j<=4;j++){
            if(!flag[j]){
                color[i]=j;
                break;
            } 
        }
    }
    for(int i=1;i<=n;i++) cout<<color[i];
    cout<<"\n";
    return 0;
}