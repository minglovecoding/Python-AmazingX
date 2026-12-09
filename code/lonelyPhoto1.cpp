//1.双向扫描+贡献法
//2.每个坐标贡献的photo是L*R+max(0,L-1)+max(0,R-1)
//3.输出ans
#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin>>n;
    string str;
    cin>>str;
    long long ans;
    vector<int>l(n,1);
    vector<int>r(n,1);
    for(int i=1;i<n;i++){
        if(str[i]==str[i-1]){
            l[i]=l[i-1]+1;
        }
    }
    for(int i=n-2;i>=0;i--){
        if(str[i]==str[i+1]){
            r[i]=r[i+1]+1;
        }
    }
    for(int i=0;i<n;i++){
        int L,R=0;
        if(i>0&&str[i]!=str[i-1]) L=l[i-1];
        if(i<n-2&&str[i]!=str[i+1]) R=r[i+1];
        ans+=1LL*L*R+max(0,L-1)+max(0,R-1);
    }
    cout<<ans<<endl;
    return 0;
}