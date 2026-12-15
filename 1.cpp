//1.当K=N一定是OK的，求最小的K是多少，所以可以把K从大到小进行遍历，并截取长度为K的字符串
//2.把截取的字符串放到set里去，并使用count计算之前是否出现过
//3.用flag进行标记，当出现重复字符串时，把flag置为false，并且跳出整个循环
//4.if(!flag) 输出K+1即是答案
#include <iostream>
#include <set>
#include <string>
using namespace std;

int main() {
    freopen("whereami.in","r",stdin);
    freopen("whereami.out","w",stdout);

    int n;
    string s;
    cin >> n >> s;
    for (int k = n; k >=1; k--) {
        set<string> seen;
        bool flag = true;
        for (int i = 0; i + k <= n; i++) {
            string s1=s.substr(i, k);
            if (seen.count(s1)>0) {
                flag = false;
                break;
            }
            seen.insert(s1);
        }
        if (!flag) {
            cout << k+1 << '\n';
            return 0;
        }
    }
}