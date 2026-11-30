## 📚动态规划：背包DP、区间DP

| 模块 | 主讲内容 | USACO 往年真题 |
| --- | --- | --- |
| 背包DP | 0-1、完全、多重、多资源、分组、计数 | [Fruit Feast，2015 December Gold](https://usaco.org/index.php?page=viewproblem2&cpid=574) |
| 区间DP | 最后合并、端点合并、重复结构 | [Modern Art 3，2021 February Gold](https://usaco.org/index.php?page=viewproblem2&cpid=1114)；[Printing Sequences，2025 February Bronze](https://usaco.org/index.php?page=viewproblem2&cpid=1493) |

首先区分恰好和最好，对于物品重量 weight、价值 value：

| 定义 | dp[0] | 其他初值 | 答案 |
| --- | --- | --- | --- |
| 总重量不超过 j 的最大价值 | 0 | 0，允许空集 | dp[W] |
| 总重量恰好 j 的最大价值 | 0 | NEG，表示不可达 | dp[W]；若仍为 NEG 则无解 |
| 总重量恰好 j 的方案数 | 1 | 0 | dp[W] |
| 能否恰好凑出 j | true | false | reachable[W] |

### 0-1 背包：先理解二维，再压缩

每件物品最多用一次。二维定义：f[i][j] 为前 i 件物品、总重量不超过 j 的最大价值。

$$
f[i][j]=\max(f[i-1][j],f[i-1][j-w_i]+v_i).
$$

两项都读取上一层。因此压成一维后，容量从大到小枚举，让 dp[j−w_i] 仍是上一层的值。

**输入约定：**第一行 n,W，接下来 n 行为重量、价值；重量为正整数。


```cpp
//时间复杂度O(nW)，空间复杂度O(W)。
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, capacity; 
    cin >> n >> capacity;
    vector<ll> dp(capacity + 1, 0); // 总重量不超过当前容量。
    for (int i = 0; i < n; ++i) {
        int weight; ll value; 
        cin >> weight >> value;
        for (int j = capacity; j >= weight; --j)
            dp[j] = max(dp[j], dp[j - weight] + value);
    }
    cout << dp[capacity] << '\n';
}
/*
A	1kg	2
B	2kg	4
C	3kg	4
D	4kg	5
  
dp[5]=dp[4]+2=2 dp[4]=dp[3]+2=2 dp[3]=dp[2]+2=2 dp[2]=dp[1]+2=2 dp[1]=2
dp[5]=dp[3]+4=6 ...dp[2]=dp[0]+4=4
dp[5]=...
  
dp[5]...
*/
```

### 完全背包：允许读取当前层

每种物品有无限件，二维转移可写成：

$$
f[i][j]=\max(f[i-1][j],f[i][j-w_i]+v_i).
$$

第二项读取当前层，表示还能继续取第 i 种物品。因此容量从小到大枚举。

输入与前一节相同，时间 O(nW)，空间 O(W)。正重量是必要的模型约定；零重量、正价值、无限件会使最优值无界，不能直接套下面代码。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, capacity; cin >> n >> capacity;
    vector<ll> dp(capacity + 1, 0);
    for (int i = 0; i < n; ++i) {
        int weight; 
        ll value; 
        cin >> weight >> value; // weight 必须为正。
        for (int j = weight; j <= capacity; ++j)
            dp[j] = max(dp[j], dp[j - weight] + value);
    }
    cout << dp[capacity] << '\n';
}
```

### 多重背包：二进制拆分用于最优化，不可直接用于计数

每种物品最多 count 件。朴素转移枚举取用数量 q：

$$
f[i][j]=\max_{0\le q\le count_i,\ qw_i\le j}
(f[i-1][j-qw_i]+qv_i).
$$

将数量 13 拆成 1、2、4、6，变成四件“捆绑物品”，每捆只能选一次。0 到 13 的任意数量都能表示，原问题就转成 0-1 背包。

注意同一个数量可能有不同捆绑表示，如 6 与 2+4。因此这份拆分适合求最优值或可达性，不能不加处理地用来统计每种原物品选取数量的方案数。

**输入约定：**n,W，随后每行 weight,value,count。先将 count 截到 W/weight，避免无效大数量。时间 O(WΣlog(count_i+1))，空间 O(W)。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, capacity; cin >> n >> capacity;
    vector<ll> dp(capacity + 1, 0);
    for (int i = 0; i < n; ++i) {
        int weight, count; ll value; cin >> weight >> value >> count;
        count = min(count, capacity / weight);
        for (ll block = 1; count > 0; block *= 2) {
            int take = (int)min<ll>(block, count);
            int bundleWeight = weight * take;
            ll bundleValue = value * take;
            for (int j = capacity; j >= bundleWeight; --j)
                dp[j] = max(dp[j], dp[j - bundleWeight] + bundleValue);
            count -= take;
        }
    }
    cout << dp[capacity] << '\n';
}
```

### 多资源 0-1 背包

每个物品同时消耗重量与时间。定义 dp[w][t] 为总重量不超过 w、总时间不超过 t 的最大价值。

转移仍然是选或不选，只是两个资源都要检查。下面两个维度都倒序，直接保证每件物品只使用一次。

**输入约定：**n,W,T，随后 n 行 weight,time,value；资源消耗为正整数。时间 O(nWT)，空间 O(WT)。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, W, T; cin >> n >> W >> T;
    vector<vector<ll>> dp(W + 1, vector<ll>(T + 1, 0));
    for (int i = 0; i < n; ++i) {
        int weight, time; ll value; cin >> weight >> time >> value;
        for (int w = W; w >= weight; --w)
            for (int t = T; t >= time; --t)
                dp[w][t] = max(dp[w][t], dp[w - weight][t - time] + value);
    }
    cout << dp[W][T] << '\n';
}
```

### 分组背包：每个已知物品组至多选一件

分组背包不是把序列切成连续段。每组里已有多个互斥候选，最多选一件，也可以不选。

使用 next=dp 表示“不选本组”；枚举该组某一件时，所有前驱都读取旧 dp。因为没有在原数组上覆盖，同一组内不会连续取两件，容量循环可以从小到大。

**输入约定：**第一行 groups,W；每组先输入物品数，再输入各物品的 weight,value。时间 O(W×物品总数)，空间 O(W+单组物品数)。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int groups, capacity; cin >> groups >> capacity;
    vector<ll> dp(capacity + 1, 0);
    for (int g = 0; g < groups; ++g) {
        int count; cin >> count;
        vector<pair<int,ll>> items(count);
        for (auto &[weight, value] : items) cin >> weight >> value;
        vector<ll> next = dp; // 允许本组不选；所有转移读取旧层。
        for (int j = 0; j <= capacity; ++j)
            for (auto [weight, value] : items)
                if (weight <= j) next[j] = max(next[j], dp[j - weight] + value);
        dp.swap(next);
    }
    cout << dp[capacity] << '\n';
}
```

如果要求每组恰好选一件，不能简单令 next=dp；需要把 next 设为不可达，仅从旧层通过选一件产生新层。

### 组合数与排列数：循环顺序改变了计数对象

面额为 1、2，目标为 3：

- 不区分取用顺序：1+1+1、1+2，共 2 种。
- 区分取用顺序：1+1+1、1+2、2+1，共 3 种。

前者按面额逐种处理；后者按当前总和，枚举最后一次取哪种面额。两者都让 dp[0]=1，但状态分类方式不同。

输入 n,target 与 n 个互不相同的正面额。以下程序先输出组合数，再输出有序序列数，两者均模 10^9+7。时间 O(n×target)，空间 O(target)。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
int main() {
    int n, target; cin >> n >> target;
    vector<int> coins(n);
    for (int &x : coins) cin >> x; // 输入正整数面额，假设互不相同。
    vector<ll> combinations(target + 1, 0), sequences(target + 1, 0);
    combinations[0] = sequences[0] = 1;
    for (int coin : coins)
        for (int sum = coin; sum <= target; ++sum)
            combinations[sum] = (combinations[sum] + combinations[sum - coin]) % MOD;
    for (int sum = 1; sum <= target; ++sum)
        for (int coin : coins)
            if (coin <= sum) sequences[sum] = (sequences[sum] + sequences[sum - coin]) % MOD;
    cout << combinations[target] << '\n' << sequences[target] << '\n';
}
```

***

### 滚动数组：

动态规划中节省空间的一种方法：只保存后续计算还会用到的状态，覆盖不再需要的旧状态。

例如： dp[i]=dp[i-1]+dp[i-2] ，计算当前项只需要前两项，因此不必保存整个数组，用两个变量就够了：

```c++
int previous2 = 0; // dp[0]
int previous1 = 1; // dp[1]

for (int i = 2; i <= n; i++) {
    int current = previous1 + previous2;
    previous2 = previous1;
    previous1 = current;
}
```

空间从 \(O(N)\) 降为 **\(O(1)\)**，时间仍是 \(O(N)\)。

对于多维 DP，例如：

```
dp[i][j] = max(dp[i-1][j], dp[i-1][j-w] + v);
```

当前层只依赖上一层，可以只保留两个数组：

```c++
next = dp; // 不选当前物品

for (int j = w; j <= W; j++) {
    next[j] = max(next[j], dp[j - w] + v);
}

dp.swap(next);
```

计算完一层后，新旧数组交换角色，反复使用，所以称为“滚动”。

***

### USACO 主讲：Printing Sequences

**2025 February Bronze** · [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1493)

程序包含 PRINT 与可嵌套的 REP，问能否只用 K≤3 条源代码中的 PRINT 输出目标序列。循环执行次数不计入 PRINT 语句数量。

可用区间 DP：dp[l][r] 表示输出这一段所需的最少 PRINT 语句数。

1. **拼接两段程序**：枚举 cut，尝试 dp[l][cut]+dp[cut+1][r]。
2. **重复一段程序**：若 [l,r] 是其长度 p 的前缀重复若干次，且 p 整除长度，则尝试 dp[l][l+p−1]，外围 REP 不增加 PRINT 数。

单个元素初值为 1。任何程序不是顶层拼接，就是一条 REP 包住更短输出，因此这两类转移可以覆盖合法程序结构。

预处理 lcp[i][j]，表示从 i、j 开始的最长相同前缀。长度 len、周期 p 的重复条件为：

$$
len\bmod p=0,\qquad lcp[l][l+p]\ge len-p.
$$

这使每个候选周期的检查降为 O(1)，总体时间 O(N³)，空间 O(N²)，适用于 N≤100。

例 [1,2,2,1,2,2]：对 [1,2,2] 写一段两条 PRINT 的程序，外围重复两次即可；同样的输出并不要求六条 PRINT。

```c++
#include <bits/stdc++.h>
using namespace std;
int main() {
    int tests; cin >> tests;
    while (tests--) {
        int n, k; cin >> n >> k;
        vector<int> a(n);
        for (int &x : a) cin >> x;
        vector<vector<int>> lcp(n + 1, vector<int>(n + 1, 0));
        for (int i = n - 1; i >= 0; --i)
            for (int j = n - 1; j >= 0; --j)
                if (a[i] == a[j]) lcp[i][j] = 1 + lcp[i + 1][j + 1];
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int length = 1; length <= n; ++length) {
            for (int l = 0; l + length <= n; ++l) {
                int r = l + length - 1;
                dp[l][r] = length;
                for (int cut = l; cut < r; ++cut)
                    dp[l][r] = min(dp[l][r], dp[l][cut] + dp[cut + 1][r]);
                for (int period = 1; period < length; ++period) {
                    if (length % period == 0 && lcp[l][l + period] >= length - period)
                        dp[l][r] = min(dp[l][r], dp[l][l + period - 1]);
                }
            }
        }
        cout << (dp[0][n - 1] <= k ? "YES" : "NO") << '\n';
    }
}
```

### USACO 主讲：Fruit Feast

**2015 December Gold** · [P4817](https://www.luogu.com.cn/problem/P4817) · [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=574)

饱腹度不能超过 T，可以无限吃两种增加值为 A、B 的水果，最多喝一次水让当前饱腹度向下取整减半。求最大饱腹度。

单一 reachable[x] 不够：同样饱腹度下，“还能不能喝水”影响未来。需要记录喝水前和喝水后两个阶段。

1. 用 before[x] 计算不喝水能到达的饱腹度；吃水果只会增加，所以 x 递增。
2. 对所有 before[x]，令 after[x/2]=true，表示在这个时刻喝水。
3. 从 after 的所有种子再递增扩展吃水果，最后从大到小找可达值。

不能把“喝水”和“吃水果”放在一个只按 x 递增的一维循环中，因为喝水会倒退到较小的 x。先分阶段，状态依赖就清楚了。

T=8、A=5、B=6：先吃 6，喝水变 3，再吃 5，达到 8。

T≤5×10^6，时间 O(T)，空间 O(T)。用字节数组保存布尔可达性，无需两个 long long 大数组。


```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int T, A, B; cin >> T >> A >> B;
    vector<unsigned char> before(T + 1, 0), after(T + 1, 0);
    before[0] = 1;
    for (int x = 0; x <= T; ++x) {
        if (!before[x]) continue;
        if (x + A <= T) before[x + A] = 1;
        if (x + B <= T) before[x + B] = 1;
    }
    for (int x = 0; x <= T; ++x)
        if (before[x]) after[x / 2] = 1;
    for (int x = 0; x <= T; ++x) {
        if (!after[x]) continue;
        if (x + A <= T) after[x + A] = 1;
        if (x + B <= T) after[x + B] = 1;
    }
    for (int x = T; x >= 0; --x) {
        if (before[x] || after[x]) { cout << x << '\n'; break; }
    }
}
```

## 区间 DP

### 按最后操作拆分一个区间

定义 dp[l][r] 为处理完整区间 [l,r] 的结果。其前驱通常是更短的区间，故按长度从小到大计算。

区间 DP 不只一种转移：有的枚举最后分割点，有的比较端点，有的检查整段重复。不能见到 dp[l][r] 就默认加区间和。

### 石子合并：链与环的区别

线性石子合并，最后一次把 [l,cut] 与 [cut+1,r] 合并，费用为整段石子数：

$$
dp[l][r]=\min_{l\le cut<r}
\{dp[l][cut]+dp[cut+1][r]+pre[r]-pre[l-1]\}.
$$

单堆 dp[i][i]=0。求最大费用时，左右两边也必须读取最大费用 DP，不能复用最小费用的 cost。

**环形处理：**将 a 复制成长度 2N，计算长度不超过 N 的区间，最后枚举 N 个起点，取 [l,l+N−1] 的答案。数组需要按 2N 分配。

[P1880 石子合并](https://www.luogu.com.cn/problem/P1880) 的输入是环；下面程序输出最小费用、最大费用，各一行。时间 O(N³)，空间 O(N²)。

自拟小例 [1,2,3]：最小 9，最大 11。单堆时两者均为 0。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
int main() {
    int n; cin >> n;
    vector<ll> a(2 * n + 1), pre(2 * n + 1, 0);
    for (int i = 1; i <= n; ++i) { cin >> a[i]; a[i + n] = a[i]; }
    for (int i = 1; i <= 2 * n; ++i) pre[i] = pre[i - 1] + a[i];
    vector<vector<ll>> small(2 * n + 1, vector<ll>(2 * n + 1, 0));
    vector<vector<ll>> large = small;
    for (int length = 2; length <= n; ++length) {
        for (int l = 1; l + length - 1 <= 2 * n; ++l) {
            int r = l + length - 1;
            small[l][r] = INF;
            large[l][r] = -INF;
            ll sum = pre[r] - pre[l - 1];
            for (int cut = l; cut < r; ++cut) {
                small[l][r] = min(small[l][r], small[l][cut] + small[cut + 1][r] + sum);
                large[l][r] = max(large[l][r], large[l][cut] + large[cut + 1][r] + sum);
            }
        }
    }
    ll answerMin = INF, answerMax = -INF;
    for (int l = 1; l <= n; ++l) {
        answerMin = min(answerMin, small[l][l + n - 1]);
        answerMax = max(answerMax, large[l][l + n - 1]);
    }
    cout << answerMin << '\n' << answerMax << '\n';
}
```

### USACO 主讲：Modern Art 3

**2021 February Gold** · [P7414](https://www.luogu.com.cn/problem/P7414) · [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=1114)

每次可以把一个区间涂成同一种颜色，允许覆盖，求完成目标序列的最少笔数。

相邻相同颜色可压缩为一个，因为它们不需要在最终图案中分开处理。定义 dp[l][r] 为涂出压缩区间的最少笔数，dp[i][i]=1。

先单独处理左端：

$$
dp[l][r]=1+dp[l+1][r].
$$

若存在 k>l 且 a[k]=a[l]，可以把处理 a[k] 的某一笔向左延伸来同时覆盖 l，再修复中间区域：

$$
dp[l][r]=\min(dp[l][r],dp[l+1][k-1]+dp[k][r]).
$$

k=l+1 时中间为空，贡献 0。必须枚举所有同色 k，不能只取最右侧同色位置。

例 [1,2,1]：先把整段涂成 1，再把中间涂成 2，共 2 笔。例 [1,2,3,1]：一笔底色 1，再补 2、3，共 3 笔。

N≤300，时间 O(N³)，空间 O(N²)。相邻压缩只会降低实际规模。


```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<int> a;
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        if (a.empty() || a.back() != x) a.push_back(x);
    }
    n = (int)a.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) dp[i][i] = 1;
    for (int length = 2; length <= n; ++length) {
        for (int l = 0; l + length <= n; ++l) {
            int r = l + length - 1;
            dp[l][r] = 1 + dp[l + 1][r];
            for (int k = l + 1; k <= r; ++k) {
                if (a[l] != a[k]) continue;
                int middle = (k == l + 1 ? 0 : dp[l + 1][k - 1]);
                dp[l][r] = min(dp[l][r], middle + dp[k][r]);
            }
        }
    }
    cout << dp[0][n - 1] << '\n';
}
```

### 分组与前缀优化（Grouped DP & Prefix Optimization）

这类题的共同特征是：

> $$
> f[i] = \min_{j<i}(f[j] + \text{cost}(j+1, i))
> $$

### 一、分组 DP（Grouped / Partition DP）

概念: 当问题要求将序列或集合划分成若干组、若干段时，就可以用分组 DP。意思是把前 i 个元素划成 k 段时，最后一段是 (j+1..i)。
$$
f[i][k] = \min_{j < i} (f[j][k-1] + \text{cost}(j+1, i))
$$

### case 1：分割数组的最小代价

给定序列 `a[1..n]`，把它划分为 k 段，使得每段的“平方和”或“方差”最小。

```C++
a = [1, 2, 3, 4], k = 2
可以分成 [1,2,3] | [4]
代价 = (1+2+3)^2 + (4)^2 = 36 + 16 = 52
```

##### 状态设计

- `dp[i][t]` = 将前 `i` 个数划成 `t` 段的最小代价
- `cost(l, r)` = `(prefix[r] - prefix[l-1])^2`

**转移方程：**
$$
dp[i][t] = \min_{j < i} (dp[j][t-1] + cost(j+1, i))
$$
通过 前缀和数组 可在 O(1) 时间计算 cost。

```c++
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<ll> a(n + 1), prefix(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        prefix[i] = prefix[i - 1] + a[i];
    }
    const ll INF = 1e18;
    vector<vector<ll>> dp(k + 1, vector<ll>(n + 1, INF));
    dp[0][0] = 0;
    // 计算 cost(j+1, i)
    auto cost = [&](int l, int r) {
        ll sum = prefix[r] - prefix[l - 1];
        return sum * sum;
    };
    for (int t = 1; t <= k; t++) {          // 分段数
        for (int i = 1; i <= n; i++) {      // 前 i 个元素
            for (int j = 0; j < i; j++) {   // 上一个分割点
                dp[t][i] = min(dp[t][i], dp[t - 1][j] + cost(j + 1, i));
            }
        }
    }
    cout << dp[k][n] << "\n";
    return 0;
}
```

***

## 连续分段 DP：枚举最后一段

### 三种“分组”不要混淆

| 模型        | 每次决策                   | 主要状态             |
| ----------- | -------------------------- | -------------------- |
| 连续分段 DP | 原序列的最后一段从哪里开始 | 已处理前缀、已分段数 |
| 分组背包    | 每个已知物品组中选哪一件   | 已处理物品组、容量   |
| 子集划分 DP | 哪些元素组成同一组         | 已处理元素集合 mask  |

下面讨论第一类。分组背包和子集划分放在第二篇。

### 恰好分 k 段，最小化“段和的平方之和”

给定数组，划成恰好 k 个非空连续段，代价：

$$
\sum_{\text{每一段 }[l,r]}\left(\sum_{i=l}^{r}a_i\right)^2.
$$

这是“段内和再平方”，不同于“每个数平方后求和”，也不同于方差。

定义 dp[t][i] 为前 i 个元素恰好分成 t 段的最小代价。最后一段为 [cut+1,i]：

$$
dp[t][i]=\min_{t-1\le cut<i}
\left(dp[t-1][cut]+(pre[i]-pre[cut])^2\right).
$$

初始化只有 dp[0][0]=0，其余 INF。t≥1 时 i≥t，防止出现空段。

例 [1,2,3,4]、k=2：

| 划分          | 代价     |
| ------------- | -------- |
| [1] / [2,3,4] | 1+81=82  |
| [1,2] / [3,4] | 9+49=58  |
| [1,2,3] / [4] | 36+16=52 |

最优值 52。以下程序时间 O(kn²)，空间 O(kn)。课堂输入应保证中间平方及答案小于 1LL<<60；例如 n≤500、0≤a[i]≤10^4。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
int main() {
    int n, k; cin >> n >> k;
    vector<ll> pre(n + 1, 0);
    for (int i = 1; i <= n; ++i) { ll x; cin >> x; pre[i] = pre[i - 1] + x; }
    if (k < 1 || k > n) { cout << -1 << '\n'; return 0; }
    vector<vector<ll>> dp(k + 1, vector<ll>(n + 1, INF));
    dp[0][0] = 0;
    for (int groups = 1; groups <= k; ++groups) {
        for (int i = groups; i <= n; ++i) {
            for (int cut = groups - 1; cut < i; ++cut) {
                if (dp[groups - 1][cut] == INF) continue;
                ll sum = pre[i] - pre[cut];
                dp[groups][i] = min(dp[groups][i], dp[groups - 1][cut] + sum * sum);
            }
        }
    }
    cout << dp[k][n] << '\n';
}
```

### **2016 January Gold** · [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=598)

### 1 从“两个人何时移动”建模成两个进度

两个人各有一条固定路线，每个时刻可以仅第一人移动、仅第二人移动，或两人同时移动。消耗为移动后的两人欧氏距离平方，最初位置不计费用。

预处理 F[i]、B[j]，表示分别走完 i、j 步后的坐标。定义 dp[i][j] 为到达这两个进度的最小总能耗：

$$
dp[i][j]=\min(dp[i-1][j],dp[i][j-1],dp[i-1][j-1])
+\|F[i]-B[j]\|^2.
$$

不存在的前驱不参与比较，dp[0][0]=0，其余 INF。两人都不动不会推进过程，费用非负，因此无需加入“原地等待”的自环转移。

### 2 手推

F 从 (0,0) 向东走一步，B 从 (0,1) 向东走一步：同时移动后距离平方为 1，答案为 1。若分别移动，至少会多计算一次中间状态的能耗。

N,M≤1000，时间 O(NM)，空间 O(NM)。它和 LCS 的状态网格相似，但每个格子的含义与合并操作不同。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
vector<pair<ll,ll>> positions(int length, ll x, ll y, const string &moves) {
    vector<pair<ll,ll>> result(length + 1);
    result[0] = {x, y};
    for (int i = 1; i <= length; ++i) {
        char c = moves[i - 1];
        if (c == 'N') ++y;
        if (c == 'S') --y;
        if (c == 'E') ++x;
        if (c == 'W') --x;
        result[i] = {x, y};
    }
    return result;
}
int main() {
    int n, m; cin >> n >> m;
    ll fx, fy, bx, by; cin >> fx >> fy >> bx >> by;
    string a, b; cin >> a >> b;
    auto f = positions(n, fx, fy, a), g = positions(m, bx, by, b);
    vector<vector<ll>> dp(n + 1, vector<ll>(m + 1, INF));
    dp[0][0] = 0; // 初始位置不计能耗。
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= m; ++j) {
            if (i == 0 && j == 0) continue;
            ll best = INF;
            if (i > 0) best = min(best, dp[i - 1][j]);
            if (j > 0) best = min(best, dp[i][j - 1]);
            if (i > 0 && j > 0) best = min(best, dp[i - 1][j - 1]);
            ll dx = f[i].first - g[j].first, dy = f[i].second - g[j].second;
            dp[i][j] = best + dx * dx + dy * dy;
        }
    }
    cout << dp[n][m] << '\n';
}
```

**2018 December Gold** · [洛谷 P5124](https://www.luogu.com.cn/problem/P5124) · [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=863)

N 头牛按顺序分成若干连续组，每组长度不超过 K。同组内每头牛的能力都变成组内最大值，求总能力最大值。

### 1 状态与转移

定义 dp[i] 为前 i 头牛分组后的最大总能力。若最后一组长度为 len，贡献为 len×这一段最大值：

$$
dp[i]=\max_{1\le len\le\min(K,i)}
\{dp[i-len]+len\cdot\max(a[i-len+1..i])\}.
$$

从 i 向左枚举 len，顺便维护当前段最大值，单次扩展 O(1)。不能在每个 len 下再重新扫描整段。

### 2 手推

[1,15,7]、K=2，dp 依次为 0、1、30、37。最后一步比较：

- 最后一组只有 [7]：30+7=37。
- 最后一组是 [15,7]：1+2×15=31。

因此 dp[3]=37。这里选择长度为 1 的最后一组更优，说明“最后一组尽量长”并不是正确的贪心。

官方样例 [1,15,7,9,2,5,10]、K=3，答案 84。

N≤10^4、K≤1000，时间 O(NK)，空间 O(N)。初始 dp 全为 0 在这里可用，是因为每个前缀都能合法分组且能力为正；不应直接推广到“恰好 t 段且存在不可达状态”的问题。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, k; cin >> n >> k;
    vector<int> skill(n + 1);
    for (int i = 1; i <= n; ++i) cin >> skill[i];
    vector<ll> dp(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int maximum = 0;
        for (int length = 1; length <= k && length <= i; ++length) {
            maximum = max(maximum, skill[i - length + 1]);
            dp[i] = max(dp[i], dp[i - length] + 1LL * maximum * length);
        }
    }
    cout << dp[n] << '\n';
}
```

**2017 January Gold** · [洛谷 P3609](https://www.luogu.com.cn/problem/P3609) · [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=694)

已知对手 N 轮手势，最多切换 K 次自己的手势，求最多胜场。初始手势任意，选择初始手势不算切换。

### 1 为什么只记录 dp[i] 不够

即使前 i 轮的胜场相同，剩余切换次数不同、当前手势不同，未来能赢的轮数也可能不同。

定义 dp[i][used][g] 为打完前 i 轮、恰好切换 used 次、当前手势 g 时的最大胜场。初始只有 used=0 合法，三种初始手势的胜场都为 0。

转移：保持手势不增加 used；换成另一个手势增加一次 used；再加当前这一轮是否获胜。

只依赖上一轮，所以用 dp 与 next 两层数组。每轮先清空 next，所有转移都读取 dp，避免同一轮结果互相污染。

### 2 小例子

对手 H、H、P、P，最多切换一次。前两轮出 P，后两轮出 S，赢 4 次。若 K=0，只能选择某一种固定手势，最多赢 2 次。

N≤10^5、K≤20，时间 O(NK)，空间 O(K)，手势维度为常数。


```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, k; cin >> n >> k;
    const int NEG = -1000000000;
    vector<array<int, 3>> dp(k + 1), next(k + 1);
    for (auto &row : dp) row.fill(NEG);
    dp[0].fill(0); // 第一轮之前免费选择初始手势，没有发生切换。
    auto wins = [](int gesture, char opponent) {
        return (gesture == 0 && opponent == 'S')
            || (gesture == 1 && opponent == 'H')
            || (gesture == 2 && opponent == 'P'); // 0:H, 1:P, 2:S
    };
    for (int i = 0; i < n; ++i) {
        char opponent; cin >> opponent;
        for (auto &row : next) row.fill(NEG);
        for (int used = 0; used <= k; ++used) {
            for (int oldGesture = 0; oldGesture < 3; ++oldGesture) {
                if (dp[used][oldGesture] == NEG) continue;
                for (int gesture = 0; gesture < 3; ++gesture) {
                    // 第一轮可直接选 gesture，不应消耗一次切换。
                    int newUsed = used + (i > 0 && gesture != oldGesture);
                    if (newUsed <= k)
                        next[newUsed][gesture] = max(next[newUsed][gesture],
                            dp[used][oldGesture] + int(wins(gesture, opponent)));
                }
            }
        }
        dp.swap(next);
    }
    int answer = 0;
    for (const auto &row : dp) for (int value : row) answer = max(answer, value);
    cout << answer << '\n';
}
```

**2019 January Gold** · [洛谷 P5196](https://www.luogu.com.cn/problem/P5196) · [官方题目](https://usaco.org/index.php?page=viewproblem2&cpid=897)

### 1 先数一行，再组合整首诗

单词可以重复使用，每个有音节数 s[i] 和韵部 c[i]。一行音节数恰好 K，整首诗有 M 行；同一押韵字母的行必须使用同一韵部，其他字母不要求使用不同韵部。

这不是“将固定单词序列切成若干段”，而是允许重复选词的有序计数。

定义 dp[t] 为组成恰好 t 个音节的单词序列数：

$$
dp[0]=1,\qquad dp[t]=\sum_{s_i\le t}dp[t-s_i].
$$

音节总数在外层、最后一个单词在内层，保证不同词序分别计数。

### 2 按最后一个词的韵部汇总

定义 ending[c] 为一行恰好 K 个音节，并且最后一个词属于韵部 c 的方案数：

$$
ending[c]=\sum_{i:c_i=c}dp[K-s_i].
$$

若押韵模式中字母 X 出现 q 次：先选一个韵部 c，这 q 行各自有 ending[c] 种写法，因此它的贡献为：

$$
\sum_c ending[c]^q.
$$

不同模式字母的贡献相乘即可。这里不是给模式字母分配互不相同的韵部。

### 3 手推

有三个单词：(1音节,韵部1)、(1音节,韵部2)、(2音节,韵部1)，每行 K=2。

dp[0]=1，dp[1]=2，dp[2]=5。ending[1]=2+1=3，ending[2]=2。

若押韵模式是 AA，答案为 3²+2²=13；若是 AB，则为 (3+2)²=25。

时间 O(NK+M+26N log M)，空间 O(N+K)，结果取模 10^9+7。单词相同音节、相同韵部不表示是同一个单词，不能把输入项随意去重。


```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll power(ll a, int exponent) {
    ll answer = 1;
    while (exponent) {
        if (exponent & 1) answer = answer * a % MOD;
        a = a * a % MOD; exponent >>= 1;
    }
    return answer;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, m, k; cin >> n >> m >> k;
    vector<int> syllables(n), rhyme(n);
    for (int i = 0; i < n; ++i) cin >> syllables[i] >> rhyme[i];
    array<int, 26> frequency{};
    for (int i = 0; i < m; ++i) { char c; cin >> c; ++frequency[c - 'A']; }
    vector<ll> dp(k + 1, 0), ending(n + 1, 0);
    dp[0] = 1;
    // 总音节数在外：计算有顺序的单词序列。
    for (int total = 1; total <= k; ++total) {
        for (int i = 0; i < n; ++i) {
            if (syllables[i] <= total)
                dp[total] = (dp[total] + dp[total - syllables[i]]) % MOD;
        }
    }
    for (int i = 0; i < n; ++i)
        ending[rhyme[i]] = (ending[rhyme[i]] + dp[k - syllables[i]]) % MOD;
    ll answer = 1;
    for (int count : frequency) {
        if (count == 0) continue;
        ll choices = 0;
        for (int c = 1; c <= n; ++c)
            choices = (choices + power(ending[c], count)) % MOD;
        answer = answer * choices % MOD;
    }
    cout << answer << '\n';
}
```

## 
