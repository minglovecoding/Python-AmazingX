//1.记录G、H牛的下标，方便做二分查找
//2.扫每个坐标i,用二分查找记录左边连续异牛L和右边异牛R
//3.每个坐标贡献的photo是L*R+max(0,L-1)+max(0,R-1)
//4.输出ans
#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long ans=0;
    cin>>n;
    string str;
    cin>>str;
    //1
    vector<int>G;
    vector<int>H;
    for(int i=0;i<str.length();i++){
        if(str[i]=='G') G.push_back(i);
        else H.push_back(i);
    }
    //2
    int L,R=0;
    for(int i=0;i<str.length();i++){
        auto &a=(str[i]=='G')?G:H;
        int L_index=lower_bound(a.begin(),a.end(),i)-a.begin()-1;
        int R_index=upper_bound(a.begin(),a.end(),i)-a.begin();
        //找的着和找不着上一个
        if(L_index>=0&&R_index<a.size()){
            L=i-a[L_index]-1;
            R=a[R_index]-i-1;
        }else{
            if(L_index<0) L=i;
            else L=i-a[L_index]-1;
            if(R_index==a.size()) R=n-i-1;
            else R=a[R_index]-i-1;
        }
        //3
        ans+=(1LL*L*R)+max(0,L-1)+max(0,R-1);
    }
    //4
    cout<<ans<<endl;
    return 0;
}