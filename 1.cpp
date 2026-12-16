#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, b;
    cin >> n >> b;
    vector<int> snow(n), depth(b), step(b);
    for (int &value : snow) cin >> value;
    for (int boot = 0; boot < b; boot++) cin >> depth[boot] >> step[boot];
  
    // reachable[i][boot]：穿着 boot 号靴子，能否到达位置 i。
    vector<vector<bool>> reachable(n, vector<bool>(b, false));
    reachable[0][0] = true;
    for (int boot = 0; boot < b; boot++) {
        for (int i = 0; i < n; i++) {
            if (!reachable[i][boot]) continue;
            // 继续穿当前靴子向前跳。
            for (int j = i + 1; j < n && j - i <= step[boot]; j++) {
                if (snow[j] <= depth[boot]) reachable[j][boot] = true;
            }
            // 可以直接跳过若干双靴子，换上后面的一双。
            for (int nextBoot = boot + 1; nextBoot < b; nextBoot++) {
                if (snow[i] <= depth[nextBoot]) reachable[i][nextBoot] = true;
            }
        }
    }
    for (int boot = 0; boot < b; boot++) {
        if (reachable[n - 1][boot]) {
            cout << boot << '\n';
            return 0;
        }
    }
}

//2-5 7
//3-4 8
//5-2 6

//2 
//Odd Odd Odd

