#include <iostream>
#include <vector>
using namespace std;
int main() {
    vector<int>a={1,1,2,2,2,3,3,3};
    sort(a.begin(),a.end());
    a.erase(unique(a.begin(),a.end()),a.end());
    for(auto &x:a) cout<<x<<" ";
    cout<<endl;
    return 0;
}