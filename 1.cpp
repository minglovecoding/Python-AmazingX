//解法2:DFS 三色标记法
#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int a[N], state[N];
int ans = 0;

void dfs(int u) {
    state[u] = 1;
    int v = a[u];
    if (state[v] == 0) {
        dfs(v);
    }
    else if (state[v] == 1) {
        // 找到环，统计环的长度
        int x = v;
        do {
            ans++;
            x = a[x];
        } while (x != v);
    }
    state[u] = 2;
}

int main() {
    freopen("shuffle.in","r",stdin);
    freopen("shuffle.out","w",stdout);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
        if (state[i] == 0) {
            dfs(i);
        }
    }
    cout << ans << endl;
}