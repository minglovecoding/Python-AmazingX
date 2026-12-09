//1.默认牛吃草的范围是Infinity
//2.每个点与其他点进行比较，如果x往右，y往上，t_x>t_y,再判断ans[y]是否大于t_y,如果大于ans[x]=t_x，否则，x和下一个点进行判断。
//3.如果x往上，y往右，也是逐个比较，只有t_x>t_y,ans[y]>t_y?ans[x]=t_x,否则继续走与其他点比较，直到最后一个点。
//4.输出所有结果
#include <bits/stdc++.h>
using namespace std;
const int INF=0x3f3f3f3f;
const int N=50+5;
struct cow{
    char direction;
    int x,y;
    int id;
}Cow[N];
int main()
{
    int n;
    cin>>n;
    //1
    vector<int>ans(n,INF);
    for(int i=0;i<n;i++){
        cin>>Cow[i].direction;
        cin>>Cow[i].x>>Cow[i].y;
        Cow[i].id=i;
    }
    sort(Cow,Cow+n,[](cow a,cow b){return a.x+a.y>b.x+b.y;});
    //2
    for(int i=0;i<n;i++){
        for(int j=0;j<i;j++){
            if(Cow[i].direction==Cow[j].direction) continue;
            int t_i,t_j;
            if(Cow[i].direction=='E'){
                t_i=Cow[j].x-Cow[i].x;
                t_j=Cow[i].y-Cow[j].y;
            }else{//3
                t_i=Cow[j].y-Cow[i].y;
                t_j=Cow[i].x-Cow[j].x;
            }
            if(t_i<0||t_j<0||t_i<=t_j) continue;
            if(t_j<ans[Cow[j].id]){
                ans[Cow[i].id]=min(t_i,ans[Cow[i].id]);
            }
        }
    }
    //4
    for(int i=0;i<n;i++){
        if(ans[i]==INF) cout<<"Infinity"<<endl;
        else cout<<ans[i]<<endl;
    }
    return 0;
}