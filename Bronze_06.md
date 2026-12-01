## 📚铜组专题：数论与图论

## 一：数论基础

### 1. 整数除法与上下取整

对于 `a >= 0、b > 0`：

```cpp
long long floorValue = a / b;
long long ceilValue = a / b + (a % b != 0);
```

- `1LL * x * y` 可避免两个 int 相乘时先溢出。

### 2. 奇偶性与取余

反复翻转一个二元状态时，只需记录翻转次数的奇偶性：

```cpp
bool flipped = false;
flipped = !flipped;
```

循环下标中，正整数 `n` 下可用：

```cpp
int next = (i + 1) % n;
int previous = (i - 1 + n) % n;
```

### 3. 不变量：交换不会改变元素的出现次数

**问题：**允许任意交换数组中的两个元素，判断 A 能否变成 B。

例如：

```c++
A = {1, 2, 2}
B = {2, 1, 2}  → 可以

A = {1, 2, 2}
B = {1, 1, 3}  → 不可以
```

虽然第二组数组总和相同，但元素出现次数不同。

### 4. 分类讨论与证明：恰好移动 K 步

问题：在数轴上从位置 `a` 出发，每步向左或向右移动 1，判断能否恰好走 K 步到达 `b`。

令：

$$
 d=|a-b| 
$$


分三种情况：

| 情况                      | 能否到达 | 原因                   |
| ------------------------- | -------- | ---------------------- |
| `K < d`                   | 不可以   | 步数不足               |
| `K >= d`，且 `K-d` 为奇数 | 不可以   | 多出的步数无法全部抵消 |
| `K >= d`，且 `K-d` 为偶数 | 可以     | 多出的步数可以组成往返 |

```c++
#include <cstdlib>
#include <iostream>
using namespace std;

bool canReach(long long a, long long b, long long k) {
    long long distance = abs(a - b);

    if (k < distance) return false;             // 情况一
    if ((k - distance) % 2 == 1) return false;  // 情况二
    return true;                               // 情况三
}

int main() {
    cout << canReach(2, 5, 2) << '\n'; // 0：至少需要 3 步
    cout << canReach(2, 5, 4) << '\n'; // 0：多出 1 步
    cout << canReach(2, 5, 5) << '\n'; // 1：多出 2 步
}
```

### 5. 逆向思考与构造：通过前缀翻转得到目标串

**问题：**初始有一个全为 `0` 的字符串。每次可以选择一个前缀，将其中的 `0、1` 全部翻转。构造操作，使字符串变成目标串。例如：

```
初始：000
目标：101

翻转前 3 个：111
翻转前 2 个：001
翻转前 1 个：101
```

**从右向左确定字符：**处理位置 `i` 时，如果当前值不对，就翻转前 `i+1` 个字符。之后只操作更短的前缀，已经确定的右侧不会再改变。

```c++
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    string target;
    cin >> target;

    vector<int> operations;
    bool flipped = false; // 未处理位置的翻转状态维护

    for (int i = (int)target.size() - 1; i >= 0; i--) {
        int current = flipped;
        int wanted = target[i] - '0';

        if (current != wanted) {
            operations.push_back(i + 1); // 翻转此前缀
            flipped = !flipped;
        }
    }

    cout << operations.size() << '\n';
    for (int length : operations) {
        cout << length << ' ';
    }
    cout << '\n';
}
```

**正确性：**每次让当前最右侧未确定的字符正确，后续操作不会影响它，最终所有位置都正确。

### 6. 枚举约数

若 `d` 是 `n` 的约数，那么 `n/d` 也是约数。两者至少有一个不超过 `sqrt(n)`。

```cpp
vector<long long> divisors(long long n) {
    vector<long long> result;
    for (long long d = 1; d <= n / d; d++) {
        if (n % d != 0) continue;
        result.push_back(d);
        if (d != n / d) result.push_back(n / d);
    }
    sort(result.begin(), result.end());
    return result;
}
```

约定 `n≥1`。枚举检查次数为 `O(sqrt(n))`，排序另计。

### 7. 最大公约数 gcd

最大公约数（GCD）：能够同时整除两个整数的最大正整数。例：`gcd(24,18)=gcd(18,6)=gcd(6,0)=6`。
$$
\gcd(a,b)=\gcd(b,a\bmod b).
$$

```cpp
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}
```

C++17 也可以直接使用 gcd(a,b)。

### 最小公倍数 lcm

对于正整数：

$$
\operatorname{lcm}(a,b)=\frac a{\gcd(a,b)}\times b.
$$

```cpp
long long lcm = a / gcd(a, b) * b;
```

先除后乘可以降低中间溢出风险，但仍需要保证最终结果能用 `long long` 表示。

### 质数判定

质数是大于 `1`、正约数只有 `1` 和自己的整数。

```cpp
bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long d = 2; d <= n / d; d++) {
        if (n % d == 0) return false;
    }
    return true;
}
```

## 二、计数与前后缀预处理

### 1. 频率与不同值数量

```cpp
vector<int> cnt(n + 1, 0); // 假设 1 <= a[i] <= n
int distinct = 0;
for (int x : a) {
    if (cnt[x] == 0) distinct++;
    cnt[x]++;
}
```

必须区分“出现了多少次”和“有多少种值”。数值范围很大时可改用 map 或离散化。

### 2. 计数对象与去重

**先明确：统计的是下标组合，还是不同的数值组合。**

例如数组：

```
a = {1, 1, 2}
```

选择两个不同下标：

| 下标组合 | 对应数值 |
| -------- | -------- |
| `(0,1)`  | `(1,1)`  |
| `(0,2)`  | `(1,2)`  |
| `(1,2)`  | `(1,2)`  |

因此：

- 不同的**下标组合**有 `3` 个。
- 不同的**无序数值组合**有 `2` 个。

```c++
#include <algorithm>
#include <iostream>
#include <set>
#include <utility>
#include <vector>
using namespace std;

int main() {
    vector<int> a = {1, 1, 2};
    int indexPairs = 0;
    set<pair<int, int>> valuePairs;
    for (int i = 0; i < (int)a.size(); i++) {
        for (int j = i + 1; j < (int)a.size(); j++) {
            indexPairs++;
            // 统一为“小的在前”，让 (1,2) 和 (2,1) 视为同一组合
            int x = min(a[i], a[j]);
            int y = max(a[i], a[j]);
            valuePairs.insert({x, y});
        }
    }
    cout << indexPairs << '\n';        // 3：下标组合数量
    cout << valuePairs.size() << '\n'; // 2：不同数值组合数量
}
```

时间复杂度上界为 \(O(N^2log N)\)，集合空间上界为 \(O(N^2)\)。

### 3. 前缀不只可以求和

统一约定：`pre[i]` 描述下标 `[0,i)`，即前 i 个元素。

| 维护的信息 | 作用 |
|---|---|
| 前缀和 | 快速求区间和 |
| 前缀频次 | 查询某种值出现多少次 |
| 前缀最大值 | 判断左侧是否存在更大的元素 |
| 前缀不同值数 | 查询前 i 个位置中有多少种值 |
| 前缀缺失数 | 统计一定数值范围中缺了多少种值 |

例如，前缀不同值数：

```cpp
vector<int> pre(n + 1, 0), cnt(n + 1, 0);
for (int i = 0; i < n; i++) {
    pre[i + 1] = pre[i] + (cnt[a[i]] == 0);
    cnt[a[i]]++;
}
```

数组 `2 1 2 3` 对应 `pre = {0,1,2,2,3}`。

但需注意**不能把所有前缀统计都相减。**前缀不同值数之差，不等于区间不同值数；例如 `1 2 1` 的区间 `[1,2]` 有两种值，但 `pre[3]-pre[1]=1`。

### 4. 后缀与最近位置

后缀从右向左处理。例如记录每个位置右侧（含自己）最近的字符 c：

```cpp
vector<int> nextPos(n + 1, n); // n 表示不存在
for (int i = n - 1; i >= 0; i--) {
    nextPos[i] = (s[i] == c ? i : nextPos[i + 1]);
}
```

使用 `nextPos[i]` 前判断是否等于 `n`。

### 5. 重新编号

当题目要求变成指定顺序时，可以按目标位置重新编号，将目标转化为递增序列。

例如：

```
原序列 A：50 10 30 20
目标序列 B：20 50 10 30
```

按照 B 中的位置建立排名：

替换后：

```
A → 2 3 4 1
B → 1 2 3 4
```

现在，“把 A 变成 B”就转化为“把新编号序列变成递增序列”。

```c++
#include <iostream>
#include <map>
#include <vector>
using namespace std;

int main() {
    vector<int> a = {50, 10, 30, 20};
    vector<int> b = {20, 50, 10, 30};

    map<int, int> rank;

    // 目标序列中的位置，就是新编号
    for (int i = 0; i < (int)b.size(); i++) {
        rank[b[i]] = i + 1;
    }

    vector<int> transformed;
    for (int x : a) {
        transformed.push_back(rank.at(x));//x在rand的位置
    }

    for (int x : transformed) {
        cout << x << ' ';
    }
    cout << '\n'; // 2 3 4 1
}
```

**为什么可行？**这里只改变元素的名字，元素在数组中的位置没有改变。交换、移动和相对顺序等关系都得到了保留。

使用 `map` 的时间复杂度为 O(Nlog N)，空间为 O(N)。

## 三：图论基础

图由节点和边组成。节点表示对象，边表示对象之间的关系。

| 题目中的对象 | 节点 | 边                     |
| ------------ | ---- | ---------------------- |
| 农场与道路   | 农场 | 两个农场之间的道路     |
| 草地种植限制 | 草地 | 两片草地必须种不同类型 |
| 奶牛传球     | 奶牛 | 一头牛把球传给另一头牛 |
| 排队相邻限制 | 奶牛 | 两头牛必须相邻         |

建图前先回答：**这条关系有没有方向？**

### 无向图与有向图

- 无向边 `(u,v)`：关系是双向的，如两块草地不能同色。
- 有向边 `u→v`：关系有方向，如牛 `u` 把球传给牛 `v`。

```mermaid
graph LR
    A["草地 1"] --- B["草地 2"]
    B --- C["草地 3"]
    C --- A
```

上图有一个环：从一个节点出发，沿不同的边绕一圈可以回到起点。

### 度数、入度与出度

| 概念         | 含义             | 代码记录       |
| ------------ | ---------------- | -------------- |
| 无向图的度数 | 与节点相连的边数 | `degree[u]`    |
| 有向图的入度 | 指向节点的边数   | `indegree[u]`  |
| 有向图的出度 | 从节点出发的边数 | `outdegree[u]` |

读入一条有向边 `u→v`：

```cpp
outdegree[u]++;
indegree[v]++;
```

注意：入度不是能到达该节点的节点总数。 它只统计直接指向它的边。

### 路径、可达性、连通块与树

- 路径：沿边依次经过若干节点形成的路线；简单路径不重复节点。
- 可达：能沿边从一个节点走到另一个节点；有向图必须遵守方向。
- 无向连通块：彼此可以到达的一组节点。
- 树：连通且无环的无向图；`N` 个节点有 `N-1` 条边。

有 `N-1` 条边不一定是树，还需要连通。树的关键性质：任意两个不同节点之间恰好有一条简单路径。

## 图的存储

### 3.1 邻接表

假设已读入节点数 `n` 和边数 `m`：

```cpp
vector<vector<int>> adj(n + 1);
for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);  // 无向图加入两个方向
}
```

有向图只加入规定方向：

```cpp
adj[u].push_back(v);  // u -> v
```

遍历邻居：

```cpp
for (int v : adj[u]) {
    // 处理 u 的邻居 v
}
```

空间复杂度为 `O(N+M)`。

### 3.2 邻接矩阵（了解）

```cpp
vector<vector<bool>> edge(n + 1, vector<bool>(n + 1, false));
edge[u][v] = true;
edge[v][u] = true;
```

可以 `O(1)` 判断两点是否直接相连，但空间为 `O(N²)`。适合节点数较小的题。

### 遍历：从一个点出发能到达哪里

以下两个函数均假设节点编号为 `1..N`，输入邻接表已按正确方向建立。

### DFS：显式栈写法

```cpp
vector<int> reachableDFS(int start, const vector<vector<int>>& adj) {
    vector<int> visited(adj.size(), 0);
    stack<int> st;
    visited[start] = 1;
    st.push(start);

    while (!st.empty()) {
        int u = st.top();
        st.pop();
        for (int v : adj[u]) {
            if (visited[v]) continue;
            visited[v] = 1;
            st.push(v);
        }
    }
    return visited;
}
```

**入栈时标记**，避免同一个节点被多条边重复加入。

### BFS：队列写法

```cpp
vector<int> reachableBFS(int start, const vector<vector<int>>& adj) {
    vector<int> visited(adj.size(), 0);
    queue<int> q;
    visited[start] = 1;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (visited[v]) continue;
            visited[v] = 1;
            q.push(v);
        }
    }
    return visited;
}
```

两种方法都能判断可达性，时间 `O(N+M)`，空间 `O(N)`，不含传入的图。

| 需求                     | 可以使用            |
| ------------------------ | ------------------- |
| 只判断能否到达           | DFS 或 BFS          |
| 无权图中求最少经过几条边 | BFS，并额外记录距离 |
| 有环图防止重复访问       | 使用 `visited`      |

***

## 真题：The Great Revegetation——相邻约束与四种颜色

- **2019 February Bronze P2**。
- [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=916)
- 数据：`N≤100，M≤150`；每个节点的度数不超过 `3`。

### 题意

每片草地选择一种编号为 `1..4` 的草。每条限制要求两片草地颜色不同。输出按草地编号排列后字典序最小的合法颜色串。

### 思路：按编号选最小可用颜色

依次处理 `u=1..N`，将已染色邻居用过的颜色标记为不可用，再选择最小的可用颜色。

```cpp
bool used[5] = {};
for (int v : adj[u]) {
    if (color[v] != 0) used[color[v]] = true;
}
for (int c = 1; c <= 4; c++) {
    if (!used[c]) {
        color[u] = c;
        break;
    }
}
```

### 为什么不会把后面逼进死路

每个节点最多有 `3` 个邻居，因此在为它染色时，最多禁用 `3` 种颜色。总有至少一种颜色可以选。

这不仅保证当前能选，还保证无论之前怎么合法选择，后面的节点都能继续完成。

### 为什么字典序最小

固定此前的选择，当前选最小合法颜色，而且后面一定能完成。任何在当前位选择更大颜色的方案，字典序都更大。

### 手算示例（自编）

限制边为 `(1,2)、(1,3)、(2,3)、(3,4)`。

| 当前草地 | 已染色邻居禁用的颜色 | 选择 |
| -------- | -------------------- | ---- |
| 1        | 无                   | 1    |
| 2        | 1                    | 2    |
| 3        | 1、2                 | 3    |
| 4        | 3                    | 1    |

结果为 `1231`。

### 参考代码

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> color(n + 1, 0);
    for (int u = 1; u <= n; u++) {
        bool used[5] = {};
        for (int v : adj[u]) used[color[v]] = true;
        for (int c = 1; c <= 4; c++) {
            if (!used[c]) {
                color[u] = c;
                break;
            }
        }
    }
    for (int u = 1; u <= n; u++) cout << color[u];
    cout << '\n';
}
```

`used[0]` 可以被标记，但不参与颜色选择，效果等价于忽略尚未染色的邻居。

复杂度：时间 `O(N+M)`，空间 `O(N+M)`。

**课堂追问：**若只有三种颜色，原来的“后面一定能完成”证明还成立吗？不成立，度数不超过三仍可能出现需要四种颜色的图，例如四节点完全图。

## 真题：Milk Factory——把所有点到终点改成反向搜索

- **2019 US Open Bronze P2**。
- [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=940)
- 数据：`N≤100`；底层无向图是一棵树，每条边被指定一个方向。

### 题意

寻找能从其他所有节点到达的节点。若不存在，输出 `-1`。

### 方法一：枚举终点，反向搜索

原图中 `u→v`，在反图存 `v→u`。

原图中存在 `x→…→target`，等价于反图中存在 `target→…→x`。

因此枚举候选终点，从它在反图中搜索，能访问全部节点就说明可行。

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<int>> rev(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        rev[v].push_back(u);
    }

    for (int target = 1; target <= n; target++) {
        vector<int> visited(n + 1, 0);
        queue<int> q;
        q.push(target);
        visited[target] = 1;
        int count = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            count++;
            for (int v : rev[u]) {
                if (visited[v]) continue;
                visited[v] = 1;
                q.push(v);
            }
        }
        if (count == n) {
            cout << target << '\n';
            return 0;
        }
    }
    cout << -1 << '\n';
}
```

正确性来自反向路径的一一对应。按编号升序枚举，第一次找到的即为最小编号答案。

复杂度：时间 `O(N²)`，空间 `O(N)`。本题只有 `N-1` 条边，单次遍历为 `O(N)`。

### 方法二：唯一零出度点（选学）

由于底层是一棵树，不可能形成有向环。

1. 从任意点沿出边前进，最终一定停在一个零出度点。
2. 若零出度点唯一，所有节点都可以到达它。
3. 若存在多个零出度点，它们之间不能到达，不存在答案。

可以只统计出度，得到 `O(N)` 解法。这里的结论依赖无有向环，一般有向图不能直接套用。

**手算：**`1→2←3` 的答案是 `2`；`1←2→3` 有两个零出度点，答案为 `-1`。

## 真题：Hoofball——传球关系、入度和二元环

- **2018 February Bronze P2**。
- [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=808)
- 数据：`N≤100`，位置互不相同。
- 定位：图论提高题，可放在掌握入度、出度之后。

### 题意

每头牛收到球后，固定传给距离最近的另一头牛；距离相同时传给左边的牛。最初至少给多少头牛发球，才能让所有牛都持球至少一次？

### 第一步：把规则变成有向边

记 `to[u]` 为牛 `u` 的传球目标，建立边 `u→to[u]`。`N>1` 时每个节点恰好有一个出边。

不必一开始排序。由于 `N≤100`，直接枚举每头牛的所有候选目标即可，耗时 `O(N²)`。

### 第二步：入度为零的牛必须最初拿到球

没有其他牛给它传球，因此不主动给它球，它就永远不能拿到球。

每个入度为零的点都至少需要一个初始球。

### 第三步：处理没有入口的二元环

在数轴上，最近的另一头牛一定是排序后的相邻牛。有向环只能是相邻两头牛互相传球，不会出现长度大于二的环。

原因：只连接相邻位置的底层无向图是路径的一部分，不可能有长度大于二的无向环；长度大于二的有向环也就不可能出现。

如果 `u、v` 互相传球，并且两者入度都是 `1`，就没有环外的牛向它们传球，需要额外给这个环一个球。

如果环有外部节点指向它，则沿反向前驱不断寻找，最终会遇到一个入度为零的点；该点发出的球已经能够进入并覆盖这个环。

### 参考代码

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> x(n);
    for (int& v : x) cin >> v;
    if (n == 1) {
        cout << 1 << '\n';
        return 0;
    }

    vector<int> to(n, -1), indegree(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (u == v) continue;
            if (to[u] == -1 ||
                abs(x[u] - x[v]) < abs(x[u] - x[to[u]]) ||
                (abs(x[u] - x[v]) == abs(x[u] - x[to[u]]) &&
                 x[v] < x[to[u]])) {
                to[u] = v;
            }
        }
        indegree[to[u]]++;
    }

    int answer = 0;
    for (int u = 0; u < n; u++) {
        if (indegree[u] == 0) answer++;
    }
    for (int u = 0; u < n; u++) {
        int v = to[u];
        if (u < v && to[v] == u &&
            indegree[u] == 1 && indegree[v] == 1) {
            answer++;
        }
    }
    cout << answer << '\n';
}
```

复杂度：时间 `O(N²)`，空间 `O(N)`。

**手算示例（自编）：**位置为 `1、2、10、11`，有两个相互独立的互传对，需要 `2` 个球。

**易错点：**同距离时比较位置而不是输入编号；互传对只计算一次；`N=1` 时单独处理。

***

## 真题 1：Palindrome Game——个位规律与证明

**2024 February Bronze，Problem 1**  
[官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1395) · [官方题解](https://usaco.org/current/data/sol_prob1_bronze_feb24.html)

**题意：**两人轮流取走正回文数颗石子，不能行动者输，判断先手是否必胜。石子数可能非常大。

**对应知识：**取余、分类、规律证明。

- 正回文数的末位不为 0，因此不是 10 的倍数。
- 非 10 的倍数，可取走末位对应的 1 至 9 颗，变成 10 的倍数。
- 从 10 的倍数出发，每次都会变成非 10 的倍数。
- 以 0 为必败起点，可归纳出：10 的倍数必败，其他必胜。

只看最后一位，不需要把整个数转成整数。

```cpp
#include <iostream>
#include <string>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        cout << (s.back() == '0' ? 'E' : 'B') << '\n';
    }
}
```

复杂度：每个数读取 `O(L)`，读取后判断 `O(1)`。L 为位数。

## 真题 2：It's Mooin' Time IV——逆向构造与翻转奇偶性

**2026 Second Contest Bronze，Problem 1**  
[官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1563) · [官方题解](https://usaco.org/current/data/sol_prob1_bronze_season26contest2.html)

**题意：**键盘有 M、O。按 O 时，先翻转已输入的全部字符，再追加 O。判断能否打出目标串；`k=1` 时输出按键方案。

**对应知识：**逆向、奇偶、构造。

从右向左，维护右边已确定的按键会翻转当前字符多少次的奇偶性。

1. 奇数次时，当前按键应与目标字符相反。
2. 偶数次时，当前按键应与目标字符相同。
3. 当前按键为 O，会额外翻转所有左侧字符。

每一位都有唯一选择，因此总能构造。

```cpp
#include <iostream>
#include <string>
using namespace std;
int main() {
    int t, k;
    cin >> t >> k;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        cout << "YES\n";
        if (k == 0) continue;
        string answer(n, 'M');
        bool flipped = false;
        for (int i = n - 1; i >= 0; i--) {
            char key = s[i];
            if (flipped) key = (key == 'M' ? 'O' : 'M');
            answer[i] = key;
            if (key == 'O') flipped = !flipped;
        }
        cout << answer << '\n';
    }
}
```

复杂度：每组 `O(N)` 时间、`O(N)` 空间。

## 真题 3：Photoshoot 2——重新编号与前缀最大值

**2022 February Bronze，Problem 2**  
[官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1204) · [官方题解](https://usaco.org/current/data/sol_prob2_bronze_feb22.html)

**题意：**每次把一头牛向左移动任意距离，求把排列 A 变成指定排列 B 的最少次数。

**对应知识：**目标排名、前缀最值、贪心。

按 B 的位置重新编号。若一个数左侧有更大的数，它必须被向左移动至少一次，否则这对数的相对顺序无法纠正。

从左向右扫描，遇到 `x < maxSeen` 就计一次；将 x 移到已处理前缀中的正确位置，一次即可。其他位置不必移动。

```cpp
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n), rank(n + 1);
    for (int& x : a) cin >> x;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        rank[x] = i;
    }
    int maxSeen = 0, answer = 0;
    for (int x : a) {
        int r = rank[x];
        if (r < maxSeen) answer++;
        maxSeen = max(maxSeen, r);
    }
    cout << answer << '\n';
}
```

复杂度：`O(N)` 时间、`O(N)` 空间。注意统计的是需要移动的元素数量，不是逆序对数量。

## 真题 4：It's Mooin' Time II——前缀不同值数与去重

**2025 January Bronze，Problem 2**  
[官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1468) · [官方题解](https://usaco.org/current/data/sol_prob2_bronze_jan25.html)

**题意：**统计不同的 `[x,y,y]` 子序列，其中 `x != y`。允许不连续，按数值组合去重。

**对应知识：**前缀不同值数、反向频次、固定一种值避免重复。

对每个 y，只使用它最右边的两次出现，记较左的位置为 i。这样 i 左边可供 x 选择的范围最大。

贡献为 `pre[i]`，但若 y 自己也在 i 左边出现，要减 1。

```cpp
#include <iostream>
#include <vector>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n), pre(n + 1), cnt(n + 1), first(n + 1, n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        int x = a[i];
        pre[i + 1] = pre[i] + (cnt[x] == 0);
        if (cnt[x] == 0) first[x] = i;
        cnt[x]++;
    }
    vector<int> rightCount(n + 1, 0);
    long long answer = 0;
    for (int i = n - 1; i >= 0; i--) {
        int y = a[i];
        if (++rightCount[y] == 2) {
            answer += pre[i] - (first[y] < i);
        }
    }
    cout << answer << '\n';
}
```

复杂度：`O(N)` 时间、`O(N)` 空间。每种 y 只贡献一次，同一种 x 由前缀去重统计，避免按下标重复计数。

## 真题 5：Hungry Cow——按事件跳跃

**2023 February Bronze，Problem 1**  
[官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1299) · [官方题解](https://usaco.org/current/data/sol_prob1_bronze_feb23.html)

**题意：**每天晚上有草就吃一捆，若干天早晨送草，求前 T 天吃掉多少。T 可达 `10^14`，送货日期递增且不超过 T。

**对应知识：**事件模拟、区间端点。

维护 `stock` 和上一个事件日 `last`。处理新送货日 d 时，先一次性结算 `[last,d)` 的消耗，再加入当天早晨的草。最后结算到 T，当天晚餐也应计入。

```cpp
#include <algorithm>
#include <iostream>
using namespace std;
int main() {
    int n;
    long long t;
    cin >> n >> t;
    long long stock = 0, last = 1, answer = 0;
    for (int i = 0; i < n; i++) {
        long long d, b;
        cin >> d >> b;
        long long used = min(stock, d - last);
        answer += used;
        stock = stock - used + b;
        last = d;
    }
    answer += min(stock, t - last + 1);
    cout << answer << '\n';
}
```

复杂度：`O(N)` 时间、`O(1)` 额外空间。最容易错的是最后一段漏加 1。

## 真题 6：Reflection——局部贡献更新

**2025 February Bronze，Problem 1**  
[官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1491) · [官方题解](https://usaco.org/current/data/sol_prob1_bronze_feb25.html)

**题意：**偶数边长的网格应满足水平、竖直对称。初始及每次翻转一个格子后，求恢复对称的最少修改数。

**对应知识：**对称分组、独立贡献、局部更新。

每个格子属于一个四格对称组。若其中有 c 个 `#`，统一成 `.` 需 c 次，统一成 `#` 需 `4-c` 次，所以贡献为 `min(c,4-c)`。

不同组互不影响。一格变化时，只重算所属组。

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main() {
    int n, q;
    cin >> n >> q;
    vector<string> g(n);
    for (string& row : g) cin >> row;
    auto cost = [&](int r, int c) {
        r = min(r, n - 1 - r);
        c = min(c, n - 1 - c);
        int count = (g[r][c] == '#')
                  + (g[r][n - 1 - c] == '#')
                  + (g[n - 1 - r][c] == '#')
                  + (g[n - 1 - r][n - 1 - c] == '#');
        return min(count, 4 - count);
    };
    int answer = 0;
    for (int r = 0; r < n / 2; r++) {
        for (int c = 0; c < n / 2; c++) answer += cost(r, c);
    }
    cout << answer << '\n';
    while (q--) {
        int r, c;
        cin >> r >> c;
        --r; --c;
        answer -= cost(r, c);
        g[r][c] = (g[r][c] == '#' ? '.' : '#');
        answer += cost(r, c);
        cout << answer << '\n';
    }
}
```

复杂度：总时间 `O(N²+Q)`，空间 `O(N²)`。必须先输出初始答案，共输出 `Q+1` 行。

## 真题 7：Moo Hunt——位掩码枚举与重复约束压缩（提高）

**2026 Second Contest Bronze，Problem 2**  
[官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1564) · [官方题解](https://usaco.org/current/data/sol_prob2_bronze_season26contest2.html)

**题意：**N 个位置各填 M 或 O。每条操作给定不同位置 x、y、z，恰好对应 MOO 时得 1 分。求最高分及达到最高分的棋盘数量。

**对应知识：**二元状态枚举、频率合并。N 不超过 20，但 K 可达 200000。

- 枚举 `2^N` 个棋盘，逐个检查 K 条操作，通常太慢。
- y、z 都要求 O，可以交换，统一为 `y<z` 并计数。
- 每个棋盘只遍历 M 位置 x 和 O 位置对 y、z，累加频次。
- 保留最高分及其方案数。不同 mask 就是不同棋盘。

```cpp
#include <algorithm>
#include <iostream>
using namespace std;
int freq[20][20][20];
int main() {
    int n, k;
    cin >> n >> k;
    for (int i = 0; i < k; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        --x; --y; --z;
        if (y > z) swap(y, z);
        freq[x][y][z]++;
    }
    int best = -1, ways = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int mPos[20], oPos[20], mc = 0, oc = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) mPos[mc++] = i;
            else oPos[oc++] = i;
        }
        int score = 0;
        for (int i = 0; i < mc; i++) {
            for (int j = 0; j < oc; j++) {
                for (int h = j + 1; h < oc; h++) {
                    score += freq[mPos[i]][oPos[j]][oPos[h]];
                }
            }
        }
        if (score > best) {
            best = score;
            ways = 1;
        } else if (score == best) {
            ways++;
        }
    }
    cout << best << ' ' << ways << '\n';
}
```

时间上界 `O(K+N³2^N)`，空间 `O(N³)`（代码按 N 的上限固定分配）。这个枚举仍是指数级，只因 N 小、检查范围已压缩，才适用；实际运行也要关注常数。

##  课后真题练习表

| 题目                                                         | 比赛                    | 考察知识点                     | 课后完成要求                                                 |
| ------------------------------------------------------------ | ----------------------- | ------------------------------ | ------------------------------------------------------------ |
| [The Great Revegetation](https://usaco.org/index.php?page=viewproblem2&cpid=916) | 2019 February Bronze P2 | 无向图、邻接约束、贪心染色     | 独立写出建图和染色；解释四种颜色足够及字典序最小的原因       |
| [Milk Factory](https://usaco.org/index.php?page=viewproblem2&cpid=940) | 2019 US Open Bronze P2  | 有向图、反向建图、可达性、出度 | 先完成搜索版本，再说明唯一零出度优化依赖什么条件             |
| [Livestock Lineup](https://usaco.org/index.php?page=viewproblem2&cpid=965) | 2019 December Bronze P3 | 相邻关系、图建模、排列枚举     | 先用字典序全排列检查约束；再观察约束图为什么由链与孤立点组成 |
| [Hoofball](https://usaco.org/index.php?page=viewproblem2&cpid=808) | 2018 February Bronze P2 | 唯一后继、入度、二元环         | 画出传球图，解释零入度点与孤立互传对为什么需要初始球         |
| [Do You Know Your ABCs?](https://usaco.org/index.php?page=viewproblem2&cpid=1059) | 2020 December Bronze P1 | 正数性质、排序、代数           | 构造“排序后第三个数不是 C”的反例，并证明最小两个数的身份     |
| [Even More Odd Photos](https://usaco.org/index.php?page=viewproblem2&cpid=1084) | 2021 January Bronze P2  | 奇偶计数、枚举答案、可行性     | 不看代码重建三个可行条件；说明剩余元素如何全部分配           |
| [Palindrome Game](https://usaco.org/index.php?page=viewproblem2&cpid=1395) | 2024 February Bronze P1 | 模 10、回文性质、简单博弈      | 分别证明必败态不能到必败态、其余状态能到必败态               |
| [The Lost Cow](https://usaco.org/index.php?page=viewproblem2&cpid=735) | 2017 US Open Bronze P1  | 绝对值、区间、倍增、模拟       | 处理向左寻找和最后一段提前停止，解释目标位置相对谁计算       |
| [Roundabout Rounding](https://usaco.org/index.php?page=viewproblem2&cpid=1443) | 2024 December Bronze P1 | 进位、十进制边界、区间计数     | 先写暴力，再推导差异区间；解释 N 不超 int 为何仍使用 long long |
