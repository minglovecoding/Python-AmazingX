## 📚动态规划：一维线性DP

### 1. 正序递推：到达第 `i` 个位置，最少花多少？

青蛙每次可以往后跳一格或两格，跳跃代价是两块石头的高度差的绝对值，求到达最后一块石头的最小总代价。

直接搜索会枚举所有跳法。有些跳法虽然前半段不同，但只要它们到达了同一块石头，之后可选的跳法就一样，所以只需要保留到达这块石头的最小代价。

1. 状态：`dp[i]` 表示到达第 `i` 块石头的最小总代价。
2. 转移：最后一步只能从 `i-1` 或 `i-2` 跳过来，两种走法取较小值。
3. 初值：`dp[0] = 0`，因为起点不用跳。
4. 顺序：从左往右算，因为 `dp[i]` 要用前面已经算好的答案。

```c++
vector<int> dp(n, 0);  // h 使用 0-based 下标

for (int i = 1; i < n; ++i) {
    dp[i] = dp[i - 1] + abs(h[i] - h[i - 1]);

    if (i >= 2) {
        dp[i] = min(dp[i], dp[i - 2] + abs(h[i] - h[i - 2]));
    }
}
```

例如高度为 `[10, 30, 40, 20]`，`dp` 是 `[0, 20, 30, 30]`。最后一块石头可以从高度 `40` 跳过来，总代价是 `30 + 20 = 50`，也可以从高度 `30` 跳过来，总代价是 `20 + 10 = 30`。

### 2. 倒序递推：从第 `i` 步开始，至少要有多少？

 **[Moorbles（2024 Feb Silver）](https://usaco.org/index.php?page=viewproblem2&cpid=1400&utm_source=chatgpt.com)**每轮都要保证弹珠数大于 `0`。先把每轮在最坏情况下能保证的最佳弹珠变化算出来，记为 `gain[i]`。

设 `need[i]` 表示第 `i` 轮开始前，至少要有多少颗弹珠才能撑到最后。如果下一轮开始前至少需要 `need[i+1]` 颗，那么这一轮结束时就必须达到这个数：
$$
{need}[i]=\max\bigl(1,\ \text{need}[i+1]-\text{gain}[i]\bigr)
$$


例如后面还需要 `3` 颗，这一轮最坏会损失 `2` 颗，那么这一轮开始前至少要有 `5` 颗。因为当前轮依赖下一轮，所以从后往前算。 算出这些门槛后，原题再从前往后尝试字典序更小的猜法，判断选完以后还够不够撑过后面的回合。

### 3. 什么情况下可以想到 DP？

当暴力解法会反复遇到**同一个子问题**，而且这个子问题的答案能用来推导更大的问题，就可以考虑动态规划。

比如青蛙可以跳一格或两格。`1 → 2 → 3` 和 `1 → 3` 是两条不同路线，但到第 `3` 块石头后，接下来能怎么跳，只取决于当前在第 `3` 块。因此，求最小总代价时，只需要保留到达第 `3` 块的最低代价。这个例子体现了 DP 的两个经典条件：

- **重叠子问题**：不同搜索路径会走到同一个状态，可以把它的答案算一次、反复用。
- **最优子结构**：在求最值的问题里，大问题的最优解可以由适当的子问题最优解推出。比如固定最后一跳从 `j` 到 `i`，前面就应该采用到达 `j` 的最低代价。

写一道 DP 题时，先回答这五个问题：

| 要素     | 要回答的问题                                             |
| -------- | -------------------------------------------------------- |
| 状态     | `dp[i]` 精确表示什么？                                   |
| 转移     | 谁能推到 `dp[i]`？这些情况取 `min`、取 `max`，还是相加？ |
| 初值     | 哪些状态一开始就知道？不可达状态怎么表示？               |
| 计算顺序 | 算 `dp[i]` 时，它依赖的状态是否已经算完？                |
| 最终答案 | 答案是某个 `dp[i]`，还是要对多个状态再取最值或求和？     |

其中最值得想清楚的是**状态**。比如「到达第 `i` 块的最低代价」有明确的终点，「前 `i` 块的最低代价」还需要说明到底完成了什么。

### 一维线性 DP 常出现的形式

| 常见形式                 | 状态怎么定义                                      | 转移怎么想                                                   |
| ------------------------ | ------------------------------------------------- | ------------------------------------------------------------ |
| 到达某个位置的最值       | `dp[i]` 表示恰好到达 `i` 的最小代价               | 问最后一步从哪来。如 Frog 1 从 `i-1`、`i-2` 转移，取较小值。 |
| 前缀里的选或不选         | `dp[i]` 表示在前 `i` 项中能取得的最大收益         | 问第 `i` 项选不选。如相邻两项不能同时选，转移是 `max(dp[i-1], dp[i-2] + a[i])`。 |
| 到达某个位置的方案数     | `dp[i]` 表示到达 `i` 的不同方案数                 | 按最后一步分类。若每次走一格或两格，两类方案互不重复，所以 `dp[i] = dp[i-1] + dp[i-2]`。 |
| 从某个位置开始的最低要求 | `dp[i]` 表示从 `i` 开始完成剩余任务所需的最少资源 | 问下一步至少需要多少，再倒推当前门槛。银组真题 *Moorbles* 就是这个方向。 |

## 1、递推与记忆化搜索

约定有 n 阶楼梯，每次走 1 阶或 2 阶，求到第 n 阶的走法数。n=0 时，什么都不做算一种方案。本例限定 0≤n≤90，答案能用 long long 保存。

定义 f[i] 为到第 i 阶的方案数。最后一步只能从 i−1 或 i−2 到达，因此：

$$
f[i]=f[i-1]+f[i-2],\qquad f[0]=1,\quad f[1]=1.
$$


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll memo[91];
ll solve(int n) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];
    return memo[n] = solve(n - 1) + solve(n - 2);
}
int main() {
    int n; cin >> n; // 教学约定：0 <= n <= 90。
    fill(memo, memo + 91, -1);
    //递推
    vector<ll> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        dp[i] += dp[i - 1];
        if (i >= 2) dp[i] += dp[i - 2];
    }
    cout << solve(n) << '\n' << dp[n] << '\n';
}
```

## 2. 序列 DP

### LIS：状态必须以当前元素结尾

给定一个序列 `a_1, a_2, ..., a_n`，求其中最长的 **严格递增子序列** 的长度。

```c++
输入:
8
10 9 2 5 3 7 101 18
输出:
4
```

- 状态：`dp[i] = 以 a[i] 结尾的 LIS 长度`
- 转移方程：`dp[i] = 1 + max{ dp[j] | j<i 且 a[j]<a[i] }`

**一、DP 版（O(n²)）**

```c++
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<int> a(n), dp(n, 1);
    for (int &x : a) cin >> x;
    int answer = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j)
            if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);
        answer = max(answer, dp[i]);
    }
    cout << answer << '\n';
}
```

##### 二、二分优化版（O(n log n)）

```c++
#include <bits/stdc++.h>
using namespace std;
// 求最长上升子序列长度 —— O(n log n) 二分优化写法
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<int> tails;  // tails[k] = 长度为 k+1 的上升子序列的最小结尾值
    for (int x : a) { // lower_bound 查找第一个 ≥ x 的位置
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end())
            tails.push_back(x);     // 如果 x 比所有结尾都大，延长序列
        else
            *it = x;                // 否则替换（更优的结尾）
    }
    cout << tails.size() << endl;
    return 0;
}
```

### LCS：最长的公共子序列

给定字符串 A、B，求最长公共子序列长度。定义 dp[i][j]为 A 的前 i 个字符与 B 的前 j 个字符的 LCS 长度。

$$
dp[i][j]=
\begin{cases}
dp[i-1][j-1]+1,&A[i-1]=B[j-1],\\
\max(dp[i-1][j],dp[i][j-1]),&A[i-1]\ne B[j-1].
\end{cases}
$$

例如：给定A = "ACDBE"，B = "ABCDE"，最长的公共子序列是 `"ACDE"`，LCS(A, B) 长度为 **4**。

### 状态定义

```
f[i][j] = A[1..i] 与 B[1..j] 的最长公共子序列长度
```

### 转移方程

```c++
if (A[i] == B[j]):
    dp[i][j] = dp[i-1][j-1] + 1
else:
    dp[i][j] = max(dp[i-1][j], dp[i][j-1])
```

- 若末尾字符相等 → 可以延长公共子序列；
- 若不相等 → 必须舍弃 A[i] 或 B[j] 中的一个，取较优解。

### 边界条件：

```c++
dp[0][*] = 0
dp[*][0] = 0 //（空串与任何字符串的 LCS 为 0）
```

```c++
#include <bits/stdc++.h>
using namespace std;
int main() {
    string A, B;
    cin >> A >> B;
    int n = A.size(), m = B.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (A[i - 1] == B[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    cout << "LCS length = " << dp[n][m] << endl;
    return 0;
}
```

### 子序列计数 & 编辑距离

###### Case 1：统计一个字符串作为另一个字符串的子序列出现次数

**例题：** S = `"babgbag"` T = `"bag"`,问 T 在 S 中作为子序列的出现次数。

### 状态定义：

```c++
f[i][j] = S 的前 i 个字符中，T 的前 j 个字符出现为子序列的次数
```

### 转移方程：

```c++
if S[i] == T[j]:
    f[i][j] = f[i-1][j-1] + f[i-1][j]
else:
    f[i][j] = f[i-1][j]
```

- 当字符相等：可选择“匹配”或“跳过”；
- 当字符不等：只能跳过 S[i]。

### 初始化：

- `f[i][0] = 1` （空串是任何字符串的子序列）
- `f[0][j>0] = 0`

```c++
int numDistinct(string s, string t) {
    int n = s.size(), m = t.size();
    vector<vector<long long>> dp(n + 1, vector<long long>(m + 1, 0));
    for (int i = 0; i <= n; i++) dp[i][0] = 1; // 空串子序列

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            dp[i][j] = dp[i-1][j];
            if (s[i-1] == t[j-1]) dp[i][j] += dp[i-1][j-1];
        }
    }
    return dp[n][m];
}
```

###### Case 2：统计不同子序列个数

**题意：**给定字符串 S，求它有多少个不同的子序列。

例如：S = `"abc"` → 子序列：`a,b,c,ab,ac,bc,abc` + 空串 = 8

**DP 思路：**

- `f[i]` = 前 i 个字符能组成的不同子序列数。

- 若当前字符 `S[i]` 首次出现，则：

  ```
  f[i] = 2 * f[i-1]
  ```

- 若 `S[i]` 曾出现过，则减去重复贡献：

  ```
  f[i] = 2 * f[i-1] - f[last[S[i]] - 1]
  ```

### C++ 模板：

```c++
int distinctSubseq(string s) {
    int n = s.size(), mod = 1e9+7;
    vector<long long> dp(n + 1);
    vector<int> last(256, -1);
    dp[0] = 1; // 空串
    for (int i = 1; i <= n; i++) {
        dp[i] = (2 * dp[i - 1]) % mod;
        if (last[s[i - 1]] != -1)
            dp[i] = (dp[i] - dp[last[s[i - 1]] - 1] + mod) % mod;
        last[s[i - 1]] = i;
    }
    return (dp[n] - 1 + mod) % mod; //减去空串
}
```

###### Case 3：经典最短编辑距离（Levenshtein Distance）

题意：最少需要多少次插入 / 删除 / 替换操作，把字符串 A 变成 B。

例如：A = `"horse"`, B = `"ros"`
 输出：`3`
 （操作：`horse → rorse → rose → ros`）

### 状态定义：

```c++
f[i][j] = 把 A[1..i] 变成 B[1..j] 的最小编辑次数
```

### 转移方程：

```c++
if A[i] == B[j]:
    f[i][j] = f[i-1][j-1]
else:
    f[i][j] = min(
        f[i-1][j] + 1,     // 删除 A[i]
        f[i][j-1] + 1,     // 插入 B[j]
        f[i-1][j-1] + 1    // 替换
    )
```

### 边界条件：

```c++
f[0][j] = j  // 把空串变成前 j 个字符（全插入）
f[i][0] = i  // 把前 i 个字符删光
```

### C++ 模板：

```c++
int minDistance(string a, string b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1];
            else
                dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
        }
    }
    return dp[n][m];
}
```

## 往年真题

| 场次         | 真题                                                         | DP 考点                                                      |
| ------------ | ------------------------------------------------------------ | ------------------------------------------------------------ |
| 2022 Dec     | [Barn Tree](https://usaco.org/index.php?page=viewproblem2&cpid=1254) | **树上后序汇总**。`sum[u]` 记录子树相对平均值的草捆盈亏。    |
| 2023 Jan     | [Following Directions](https://usaco.org/index.php?page=viewproblem2&cpid=1279) | **二维网格 DP**。每个格子把经过自己的牛数传给右边或下边。    |
| 2023 US Open | [Field Day](https://usaco.org/index.php?page=viewproblem2&cpid=1327) | **位掩码状态**。`dist[mask]` 记录到最近已有队伍的最少翻转位数。 |
| 2023 US Open | [Pareidolia](https://usaco.org/index.php?page=viewproblem2&cpid=1328) | **一维倒序 DP**。找到最早匹配完一个 `bessie` 的位置，再接上那个位置之后的答案。 |
| 2024 Jan     | [Potion Farming](https://usaco.org/index.php?page=viewproblem2&cpid=1375) | **树形 DP**。子树能收集的药水数，取「子树叶子数」和「各孩子的答案加当前节点药水数」中的较小值。 |
| 2024 Feb     | [Moorbles](https://usaco.org/index.php?page=viewproblem2&cpid=1400) | **一维倒序 DP＋贪心**。预处理从每轮开始至少要有多少弹珠，才能保证撑到最后。 |
| 2024 US Open | [The ’Winning’ Gene](https://usaco.org/index.php?page=viewproblem2&cpid=1424) | **二维字符串 DP**。若 `s[i] == s[j]`，则 `lcp[i][j] = 1 + lcp[i+1][j+1]`，否则为 `0`。 |
| 2025 US Open | [Ski Slope](https://usaco.org/index.php?page=viewproblem2&cpid=1520) | **树上路径状态**。从父节点继承到根路径的总收益和最大的 11 个难度，再加入当前边。 |
