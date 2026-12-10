//1.对K分类讨论，分别判断K=1、2、3的情况
//2.当K=2时，把相同元素集合成一个个的block，再用滑动的窗口的方法判断block是否相同，如果block.size()小于2，不用判断
//3.当K=3时，枚举block的length,必须能被整段整除。先用滑动窗口判断block完全相同，然后枚举block里划分点，分左端和右段，拿check1和check2分别判断
#include <bits/stdc++.h>
using namespace std; 
int n,k;
vector<int>sequence;
 
void solve(){
    auto check1=[](int l,int r){
        for(int i=l;i+1<=r;i++){
            if(sequence[i]!=sequence[i+1]) return false;
        }
        return true;
    };

    auto check2=[](int l,int r){
        vector<pair<int,int>>blk;
        //2.
        for(int i=l;i<=r;i++){
            if(blk.size() && sequence[i]==sequence[i-1]){
                blk.back().second++;
            }else{
                blk.push_back({sequence[i],1});
            }
        }
        //周期判断
        if(blk.size()<=2||blk.size()%2==0){
            for(int i=0;i+2<blk.size();i++){
                if(blk[i]!=blk[i+2]) return false;
            }
            return true;
        }
        return false;
    };
    //3.
    auto check3=[&](int l,int r){
        for(int blklen=1;blklen<=r-l+1;blklen++){
            if((r-l+1)%blklen) continue;
            bool flag=true;
            for(int i=l;i+blklen<=r;i++){
                flag&=(sequence[i]==sequence[i+blklen]);
            }
            if(!flag) continue;

            for(int i=l;i<l+blklen;i++){
                if((check1(l,i)&&check2(i+1,l+blklen-1))|| (check2(l,i)&&check1(i+1,l+blklen-1))){
                    return true;
                }
            }
        }
        return false;
    };

    //1.
    if(k==1) cout<<(check1(0,n-1)?"YES":"NO")<<"\n";
    if(k==2) cout<<(check2(0,n-1)?"YES":"NO")<<"\n";
    if(k==3) cout<<(check3(0,n-1)?"YES":"NO")<<"\n";
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin>>T;
    while(T--){
        cin>>n>>k;
        sequence.resize(n);
        for(auto &x:sequence) cin>>x;
        solve();
    }
    return 0;
}