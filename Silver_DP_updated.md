## 📚线性动态规划：从状态设计到真题建模

## 一、课程路线：

| 学习主题 | 配套例题 | 本节要回答的问题 |
| --- | --- | --- |
| 从搜索到记忆化、递推 | 爬楼梯、Frog 1 教学模型 | 哪些不同历史可以合并？ |
| 增加必要的状态维度 | Hoof, Paper, Scissors，2017 January Silver | 为什么只记录轮数还不够？ |
| 可达性 DP | Snow Boots，2018 February Silver | 到同一位置、穿不同靴子，能不能视为同一个状态？ |
| 倒序 DP 与字典序贪心 | Moorbles，2024 February Silver | 为什么要从结尾反推最低资源门槛？ |
| 字符串后缀 DP 与贡献统计 | Pareidolia，2023 US Open Silver | 怎样把所有子串的答案压缩为每个左端点一个状态？ |
| 网格递推与增量维护 | Following Directions，2023 January Silver | 一次修改后，哪些状态真正受影响？ |
| 基础树形 DP | Potion Farming，2024 January Silver | 子树能提供多少容量，又能贡献多少答案？ |

LIS、LCS、编辑距离等保留为文末选学，帮助扩展状态设计能力。

## 二、什么情况下考虑动态规划？

**[Frog 1](https://atcoder.jp/contests/dp/tasks/dp_a) **：青蛙每次可以往后跳一格或两格，跳跃代价是两块石头的高度差的绝对值，求到达最后一块石头的最小总代价。例如高度为 `[10, 30, 40, 20]`，最后一块石头可以从高度 `40` 跳过来，总代价是 `30 + 20 = 50`，也可以从高度 `30` 跳过来，总代价是 `20 + 10 = 30`。

直接搜索会枚举所有跳法。有些跳法虽然前半段不同，但只要它们到达了同一块石头，之后可选的跳法就一样，所以只需要保留到达这块石头的最小代价。

比如此例中`1 → 2 → 3` 和 `1 → 3` 是两条不同路线，但到第 `3` 块石头后，接下来能怎么跳，只取决于当前在第 `3` 块。因此，求最小总代价时，只需要保留到达第 `3` 块的最低代价。

 DP 的两个经典条件：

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

**总结**：当暴力解法会反复遇到同一个子问题，而且这个子问题的答案能用来推导更大的问题，就可以考虑动态规划。

## 三、从递归到记忆化，再到递推

### 1. 爬楼梯：一个状态不必重复计算

教学模型：有 n 阶楼梯，每次走 1 阶或 2 阶，求走到第 n 阶的方案数。限定 `0 <= n <= 90`，答案使用 `long long`；n=0 时，不走也是一种方案。

最后一步只能从 n−1 或 n−2 来，两类方案互不重复：

$$
f(n)=f(n-1)+f(n-2),\qquad f(0)=f(1)=1.
$$

普通递归会反复计算 `f(3)`、`f(4)` 等相同子问题。记忆化搜索保存每次计算的结果；递推则先计算小状态，再计算大状态。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll memo[91];
ll solve(int n) {//记忆化递归
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];
    return memo[n] = solve(n - 1) + solve(n - 2);
}

int main() {
    int n;
    cin >> n;
    fill(memo, memo + 91, -1);
    vector<ll> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {//递推
        dp[i] += dp[i - 1];
        if (i >= 2) dp[i] += dp[i - 2];
    }
    cout << solve(n) << '\n'; // 记忆化答案
    cout << dp[n] << '\n';   // 递推答案，与上一行相同
}
```

两种方法均为 O(n) 时间、O(n) 空间。记忆化搜索递归深度过大时有栈风险；不是所有状态图都能直接用“递归加 memo”解决，仍需检查是否存在循环依赖。

### 2. Frog 1：到达位置的最小代价

[AtCoder Educational DP Contest — Frog 1](https://atcoder.jp/contests/dp/tasks/dp_a) 

从石头 0 出发，每次向前跳一格或两格，费用为两块石头的高度差绝对值。

- `dp[i]`：恰好到达石头 i 的最小总代价。
- `dp[0]=0`。
- 其他位置从最后一跳的来源转移。

$$
dp[i]=\min\bigl(dp[i-1]+|h_i-h_{i-1}|,\ dp[i-2]+|h_i-h_{i-2}|\bigr).
$$

第二项只在 `i >= 2` 时考虑。

```cpp
// h 使用 0-based 下标，n >= 1。
vector<long long> dp(n, 0);
for (int i = 1; i < n; i++) {
    dp[i] = dp[i - 1] + abs(h[i] - h[i - 1]);
    if (i >= 2) {
        dp[i] = min(dp[i], dp[i - 2] + abs(h[i] - h[i - 2]));
    }
}
```

例如 `h=[10,30,40,20]`，得到 `dp=[0,20,30,30]`。最后一步从石头 1 跳到石头 3，总代价为 `20+10=30`。

## 四、增加状态维度：

[2017 January Silver — Hoof, Paper, Scissors](https://usaco.org/index.php?page=viewproblem2&cpid=691)

### 1. 题意与建模

已知对手 N 轮的手势，自己最多更换一次手势，求最多获胜多少轮。H 胜 S，S 胜 P，P 胜 H。

若只记 `dp[i]`，无法知道当前使用什么手势、换手势机会是否已经使用。因此定义：

$$
dp[i][used][g]=\text{打完前 i 轮，已经换过 used 次，当前手势为 g 的最多胜场}.
$$

`used` 为 0 或 1，`g` 为 H、P、S 三种之一，对于相同状态，只保留胜场最多的方案，因为它们未来能够做的选择相同。

### 2. 按“本轮是否换手势”分类

每轮有两种选择，从状态 `dp[i][used][g]` 出发：

- **继续使用手势 `g`**，更新：

  ```c++
  dp[i + 1][used][g]
  ```

- **还没换过手势**，可以换成另一个手势 `h`，更新：

  ```c++
  dp[i + 1][1][h]
  ```

两种转移都要加上“新手势能否赢下本轮”的分数。

初始化与答案：比赛开始前，可以自由选择初始手势：

```
dp[0][0][g] = 0;
```

其他状态设为-1，表示不可达。最终对所有 `dp[n][used][g]` 取最大值，因为不一定必须更换手势。

### 3. 完整代码

```cpp
#include <bits/stdc++.h>
using namespace std;
const int Nmax = 100005;
const int NEG = -1;
int dp[Nmax][2][3];

// H=0，P=1，S=2
int win(int me, int other) {
    return (me == 0 && other == 2) ||
           (me == 1 && other == 0) ||
           (me == 2 && other == 1);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    // 初始化：不可达状态为负无穷
    for (int i = 0; i <= n; i++) {
        for (int used = 0; used <= 1; used++) {
            for (int g = 0; g < 3; g++) {
                dp[i][used][g] = NEG;
            }
        }
    }

    // 初始手势可以自由选择
    for (int g = 0; g < 3; g++) {
        dp[0][0][g] = 0;
    }

    for (int i = 0; i < n; i++) {
        char c;
        cin >> c;
        int other = (c == 'H' ? 0 : c == 'P' ? 1 : 2);
        for (int used = 0; used <= 1; used++) {
            for (int g = 0; g < 3; g++) {
                if (dp[i][used][g] == NEG) continue;

                // 1. 继续使用当前手势
                dp[i + 1][used][g] = max(
                    dp[i + 1][used][g],
                    dp[i][used][g] + win(g, other)
                );

                // 2. 第一轮之后，可以使用一次换手势机会
                if (used == 0 && i > 0) {//打完一轮才更换比较好，不然没必要白白浪费更换机会
                    for (int h = 0; h < 3; h++) {
                        if (h == g) continue;

                        dp[i + 1][1][h] = max(
                            dp[i + 1][1][h],
                            dp[i][0][g] + win(h, other)
                        );
                    }
                }
            }
        }
    }
    int answer = 0;
    for (int used = 0; used <= 1; used++) {
        for (int g = 0; g < 3; g++) {
            answer = max(answer, dp[n][used][g]);
        }
    }
    cout << answer << '\n';
    return 0;
}
//时间复杂度O(N)
```

```c++
//使用滚动数组
//dp[used][g] 保存上一轮的结果，next[used][g] 保存这一轮的结果。
#include <bits/stdc++.h>
using namespace std;

const int NEG = -1;

int win(int me, int other) {
    return (me == 0 && other == 2) ||
           (me == 1 && other == 0) ||
           (me == 2 && other == 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // H=0，P=1，S=2
    int dp[2][3] = {
        {0, 0, 0},
        {NEG, NEG, NEG}
    };

    for (int i = 0; i < n; i++) {
        char c;
        cin >> c;
        int other = (c == 'H' ? 0 : c == 'P' ? 1 : 2);

        int next[2][3] = {
            {NEG, NEG, NEG},
            {NEG, NEG, NEG}
        };

        for (int used = 0; used <= 1; used++) {
            for (int g = 0; g < 3; g++) {
                if (dp[used][g] == NEG) continue;

                // 不换手势
                next[used][g] = max(
                    next[used][g],
                    dp[used][g] + win(g, other)
                );

                // 更换一次手势
                if (used == 0 && i > 0) {
                    for (int h = 0; h < 3; h++) {
                        if (h == g) continue;

                        next[1][h] = max(
                            next[1][h],
                            dp[0][g] + win(h, other)
                        );
                    }
                }
            }
        }
        swap(dp, next);
    }

    int answer = 0;
    for (int used = 0; used <= 1; used++) {
        for (int g = 0; g < 3; g++) {
            answer = max(answer, dp[used][g]);
        }
    }
    cout << answer << '\n';
    return 0;
}
```

## 五、可达性 DP：Snow Boots

**真题：** [2018 February Silver — Snow Boots](https://usaco.org/index.php?page=viewproblem2&cpid=811)

### 1. 为什么只记录位置不够？

每双靴子有两个属性：能承受的雪深、一次能向前跳多远。靴子按顺序放在背包中，只能换成编号更大的靴子，可以跳过若干双。

同样站在位置 i，当前靴子不同时，下一步能去的位置不同，所以必须记住“位置 + 靴子”。

本题使用 0-based 下标，定义：

$$
reachable[i][b]=\text{能否穿着第 b 双靴子到达位置 i}.
$$

它保存的是真假值，不是最小代价。穿到编号 b 时，前面 b 双靴子都已丢弃，丢弃数量由 b 直接确定，不需要再增加一个费用维度。

### 2. 两类转移

1. **向前跳：** 从 `(i,b)` 到 `(j,b)`，要求 `0 < j-i <= step[b]` 且 `snow[j] <= depth[b]`。
2. **换靴子：** 从 `(i,b)` 到 `(i,nextBoot)`，要求 `nextBoot>b` 且新靴子能承受当前位置雪深。

旧靴子能承受当前位置已经由当前可达状态保证。中间跳过但没有穿上的靴子，不必承受当前位置雪深。

### 3. 为什么这个循环顺序正确？

外层靴子编号递增，内层位置递增：

- 跳跃只到同一靴子、更靠后的位置。
- 换靴子只到更大的靴子编号。

每次转移都指向以后处理的状态，因此不存在循环依赖。初始化 `reachable[0][0]=true`，因为起点雪深为 0，第一双靴子可以穿上。

### 4. 完整代码

```cpp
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
    vector<vector<char>> reachable(n, vector<char>(b, false));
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
```

有 NB 个状态，每个状态尝试至多 N 个位置、B 双后续靴子，总时间上界：

$$
O\bigl(NB(N+B)\bigr).
$$

空间 O(NB)。本题 N、B 均不超过 250，此写法可以用于完整数据。官方样例答案为 2，即最后使用 0-based 的第 2 双、也就是输入中的第 3 双靴子。

### 5. 小例子

雪深为 `[0,4,0]`：

- 第 0 双：承受雪深 0，步长 1，无法离开起点。
- 第 1 双：承受雪深 4，步长 1，可以走到终点。

到起点的两种状态 `(0,0)` 与 `(0,1)`，后续能力不同，不能只用一个 `visited[0]` 合并。

本题也可以用带已访问标记的 DFS 遍历状态图。DFS 与这里的递推共享同一组状态和合法转移，只是访问顺序不同。

## 六、倒序 DP 与字典序贪心：Moorbles

**真题：** [2024 February Silver — Moorbles](https://usaco.org/index.php?page=viewproblem2&cpid=1400)

### 1. 为什么不直接按弹珠数做 DP？

每轮猜 Even 或 Odd。猜对获得对手拿出的 a 颗弹珠，猜错损失 a 颗；弹珠数降至 0 就失败。要求无论对手如何选择，都能撑过全部轮次，并输出字典序最小的猜法序列。

初始弹珠数可达 10^9，轮数可达 3×10^5，不能建立“轮数 × 弹珠数”的大表。

关键性质：**如果 x 颗弹珠能撑过某段后续轮次，那么比 x 更多的弹珠也能。** 因而只需记录最低门槛，而不是每个可能的弹珠数。

### 2. 先把对手选择压缩为最坏变化

`change[i][p]`：第 i 轮猜奇偶性 p 时，所有对手选择中最小的弹珠变化，0 表示 Even、1 表示 Odd。

对每个可能的数 a：猜中变化为 `+a`，猜错为 `-a`，分别取最小值。

例如本轮可能拿 2 或 5：

| 猜法 | 对手拿 2 | 对手拿 5 | 最坏变化 |
| --- | --- | --- | --- |
| Even | +2 | −5 | −5 |
| Odd | −2 | +5 | −2 |

我们保证的是对手采取最不利选择时也能存活，而不是只考虑对手可能给出的最大收益。

### 3. 倒推最低需求

定义 `need[i]` 为第 i 轮开始前，存在保底方案撑到最后所需的最少弹珠数。

完成 M 轮后仍必须至少有 1 颗，所以：

$$
need[M]=1.
$$

本轮为了“能存活”，应取两种猜法中较大的最坏变化：

$$
gain[i]=\max(change[i][0],change[i][1]).
$$

$$
\boxed{need[i]=\max(1,\ need[i+1]-gain[i])}.
$$

当前依赖下一轮的需求，因此从后往前计算。外层的 `max(1,...)` 是因为本轮开始前也不能已经输掉。

### 4. 为什么不能直接输出 gain 对应的猜法？

最大化最坏变化只用于判断“是否存在活下去的办法”。原题还要求字典序最小，Even 比 Odd 小，所以构造时：

1. 从前往后，优先尝试 Even。
2. 若 `current+change[i][0] >= need[i+1]`，后面仍有保底方案，选择 Even。
3. 否则选择 Odd；当前状态已知可行，所以另一种猜法一定能保证存活。

`current` 始终记录这段猜法执行后的最坏弹珠数，不是预测对手实际会怎么出。

### 5. 完整代码

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    ll initial;
    int m, k;
    cin >> initial >> m >> k;
    // change[i][0]：猜 Even 的最坏变化；change[i][1]：猜 Odd。
    vector<array<ll, 2>> change(m);
    const ll INF = (1LL << 60);
    for (int i = 0; i < m; i++) {
        change[i].fill(INF);
        for (int j = 0; j < k; j++) {
            int value;
            cin >> value;
            for (int parity = 0; parity < 2; parity++) {
                ll delta = (value % 2 == parity ? value : -value);
                change[i][parity] = min(change[i][parity], delta);
            }
        }
    }
    // need[i]：第 i 轮开始前，为保证撑到最后，至少需要的弹珠数。
    vector<ll> need(m + 1, 1);
    for (int i = m - 1; i >= 0; i--) {
        ll bestGain = max(change[i][0], change[i][1]);
        need[i] = max(1LL, need[i + 1] - bestGain);
    }
    if (initial < need[0]) {
        cout << -1 << '\n';
        return;
    }
    ll current = initial;
    for (int i = 0; i < m; i++) {
        // 只要猜 Even 后仍有保底方案，就优先选字典序较小的 Even。
        int parity = (current + change[i][0] >= need[i + 1] ? 0 : 1);
        if (i > 0) cout << ' ';
        cout << (parity == 0 ? "Even" : "Odd");
        current += change[i][parity];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
}
```

时间 O(MK)，空间 O(M)，弹珠数与需求用 `long long`。样例前 3 轮为 `(2,5)`、`(1,3)`、`(1,3)`，初始 10 颗，输出 `Even Even Odd`。

### 6. 课堂总结

1. 数值范围太大，先寻找可行性的单调性。
2. 将所有可行资源值压缩成最低门槛。
3. 倒序 DP 求门槛，正序贪心构造答案。

这道题是“DP 帮贪心判断后面是否还能完成”，不是看到字典序就直接局部选 Even。

## 七、字符串后缀 DP：Pareidolia

**真题：** [2023 US Open Silver — Pareidolia](https://usaco.org/index.php?page=viewproblem2&cpid=1328)

### 1. 先区分子串与子序列

- 原题要枚举的是原字符串的所有连续子串。
- 在每个子串内部，可以删除字符，留下若干连续拼接的 `bessie`，所以匹配的是子序列。

`B(s)` 是能留下多少份 `bessie` 的最大值，不是选出 `bessie` 的方案数。同一个子串有很多种匹配方式，也只取最大份数。

### 2. 先求一个字符串的 B 值

从左往右贪心匹配 `bessie` 的每个字母，完成一份后，再从后面继续匹配下一份。

为什么选择最早完成的一份？因为它给后续留下的后缀最多，不会比更晚完成的选择更差。

如果对所有 O(N^2) 个子串分别重新匹配，时间太高。接下来合并“左端点相同”的子问题。

### 3. 状态：固定左端点，合并所有右端点

使用 0-based 下标，定义：

$$
dp[i]=\sum_{r=i}^{N-1}B(t[i\dots r]).
$$

设从 i 开始，贪心最早在位置 e−1 完成第一份 `bessie`，即 e 是匹配结束后的下一个位置。

- 右端点小于 e−1：无法匹配一份，贡献 0。
- 右端点从 e−1 到 N−1：每个子串至少贡献 1，共 `N-e+1` 个。
- 第一份之后还能匹配多少：恰好对应从 e 出发的后续问题，总贡献为 `dp[e]`。

于是：

$$
\boxed{dp[i]=(N-e+1)+dp[e]}.
$$

若从 i 开始无法匹配一份，则 `dp[i]=0`。设 `dp[N]=0`，最终答案为所有 `dp[i]` 之和。

这里 `e>i`，所以从后往前计算。**`dp[i]` 是答案的总和，不是“以 i 为起点最多匹配几份”。**

### 4. 怎样快速找到 e？

预处理 `nextPos[i][c]`：从 i 开始，字符 c 第一次出现的位置。不存在时为 N。

从后往前复制下一行，再更新当前字符的位置。之后每个 i 只查 6 次，就能找到最早匹配完成的位置。

### 5. 完整代码

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int n = int(s.size());
    const string target = "bessie";
    // nextPos[i][c]：从 i 开始，字符 c 第一次出现的位置；不存在则为 n。
    vector<array<int, 26>> nextPos(n + 1);
    nextPos[n].fill(n);
    for (int i = n - 1; i >= 0; i--) {
        nextPos[i] = nextPos[i + 1];
        nextPos[i][s[i] - 'a'] = i;
    }
    // dp[i]：所有以 i 为左端点的子串，其 B 值之和。
    vector<ll> dp(n + 1, 0);
    ll answer = 0;
    for (int i = n - 1; i >= 0; i--) {
        int pos = i;
        bool found = true;
        for (char c : target) {
            int at = nextPos[pos][c - 'a'];
            if (at == n) {
                found = false;
                break;
            }
            pos = at + 1;
        }
        if (found) {
            // pos 是最早匹配完一个 bessie 后的下一个位置。
            dp[i] = (n - pos + 1LL) + dp[pos];
        }
        answer += dp[i];
    }
    cout << answer << '\n';
}
```

预处理 O(26N)，每个起点匹配 6 个字母，DP 为 O(N)，总时间 O(26N+6N)，固定字母表下记作 O(N)；空间 O(26N)。不要把这份 `nextPos` 实现说成 O(1) 额外空间。

答案可超过 `int`，必须用 `long long`。它与更省空间的“6 个等待状态 + 扫描贡献”方法不同，本课先选用更接近一维后缀 DP 的写法。

### 6. 手推：bessiebessie

长度 N=12。从 i=0 出发，第一份最早在下标 5 结束，因此 e=6：

$$
dp[0]=12-6+1+dp[6]=7+1=8.
$$

`dp[1]` 到 `dp[6]` 都为 1，其他状态为 0。因此总答案为 `8+6=14`，与官方样例一致。

## 八、网格递推与增量维护：Following Directions

**真题：** [2023 January Silver — Following Directions](https://usaco.org/index.php?page=viewproblem2&cpid=1279)

### 1. 题意到状态

N×N 个格子中每格最初有一头牛，每个路标指向右边或下边。牛沿路标走到边界饲料槽，产生对应费用。随后多次修改一个路标，输出每次修改后的总费用。

每头牛分别沿路模拟很重复，因为很多牛会汇入同一路径。定义：

$$
flow[r][c]=\text{经过格子 (r,c) 的牛数，包括原本住在该格子的牛}.
$$

它可以由上方和左方汇入：

$$
flow[r][c]=1+\text{上方指向这里的流量}+\text{左方指向这里的流量}.
$$

也可以采用“向后推”的代码：处理一个格子，将它的全部流量加给唯一后继。每一步行列和都增加，没有环，按从上到下、从左到右的顺序处理即可。

**初始部分是有向无环网格上的计数递推；完整题目的重点还包括修改后的增量维护。** 只写初始 DP 并不等于完成全题。

### 2. 翻转一个路标，影响哪些牛？

路标在 `(r,c)` 翻转时，来到这个格子的牛数 `flow[r][c]` 不变。受影响的是这批牛接下来去哪里，而不是只有原本住在这里的那一头牛。

设 `amount=flow[r][c]`：

1. 沿旧后续路径减去 amount。
2. 翻转路标。
3. 沿新后续路径加上 amount。
4. 到达边界时，给总费用加上 `变化流量 × 该槽价格`。

从当前格子的下一格开始修改，因为当前格子的进入流量没有改变。旧路与新路若在后面汇合，先减后加会在公共后缀自动抵消。

### 3. 完整代码

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<string> direction(n);
    vector<int> rightCost(n), bottomCost(n);
    for (int r = 0; r < n; r++) cin >> direction[r] >> rightCost[r];
    for (int &cost : bottomCost) cin >> cost;
    vector<vector<int>> flow(n + 1, vector<int>(n + 1, 0));
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            flow[r][c]++; // 这个格子原本也有一头牛。
            if (direction[r][c] == 'R') flow[r][c + 1] += flow[r][c];
            else flow[r + 1][c] += flow[r][c];
        }
    }
    ll answer = 0;
    for (int i = 0; i < n; i++) {
        answer += 1LL * flow[i][n] * rightCost[i];
        answer += 1LL * flow[n][i] * bottomCost[i];
    }
    cout << answer << '\n';
    // 从指定格子出发，把后续路径上的流量增减 delta。
    auto updatePath = [&](int r, int c, int delta) {
        while (r < n && c < n) {
            flow[r][c] += delta;
            if (direction[r][c] == 'R') c++;
            else r++;
        }
        flow[r][c] += delta;
        int cost = (c == n ? rightCost[r] : bottomCost[c]);
        answer += 1LL * delta * cost;
    };
    int q;
    cin >> q;
    while (q--) {
        int r, c;
        cin >> r >> c;
        r--; c--;
        int amount = flow[r][c];
        // 起点自己的流量不变，因此从旧路径的下一格开始删除。
        if (direction[r][c] == 'R') updatePath(r, c + 1, -amount);
        else updatePath(r + 1, c, -amount);
        direction[r][c] = (direction[r][c] == 'R' ? 'D' : 'R');
        if (direction[r][c] == 'R') updatePath(r, c + 1, amount);
        else updatePath(r + 1, c, amount);
        cout << answer << '\n';
    }
}
```

每条路径只向右或向下，长度 O(N)。初始 O(N^2)，每次修改 O(N)，总时间 O(N^2+NQ)，空间 O(N^2)。总费用用 `long long`。

官方样例初始费用为 602，第一次翻转后是 701。差值 99，来自一头牛从价格 1 的槽改到价格 100 的槽。

### 4. 本节要学会什么？

不只是会写网格递推，还要问：**状态改变后，是否真的需要重算整个表？** 本题依靠唯一后继，把一次修改的影响限制在两条路径上。

## 九、基础树形 DP：Potion Farming

**真题：** [2024 January Silver — Potion Farming](https://usaco.org/index.php?page=viewproblem2&cpid=1375)

### 1. 先确定最少遍历次数

每次从根节点 1 出发，沿一条简单路径走到某个房间。为了用最少次数覆盖整棵树，每个根以外的叶子都必须到达一次，因此最少次数为叶子数 L。

每次遍历只会生成一瓶药水，没拿到就消失。因此只考虑给定生成序列的前 L 项，统计 `pot[u]`：这 L 次里，有多少瓶药水生成在 u。

### 2. 为什么可以暂时忽略生成顺序？

一次遍历可以看成选择一个叶子。位于 u 的药水，只能由终点在 u 子树中的遍历获得。

可以先把每瓶准备获取的药水匹配给一片不同的后代叶子，再按药水生成的时间执行对应遍历。剩余时间安排未使用的叶子即可。因此转化成“药水与后代叶子容量”的分配问题，不是在同一次遍历里收集多瓶药水。

### 3. 定义两个子树状态

- `leaves[u]`：u 子树中叶子的数量，也就是可以分配的遍历次数。
- `dp[u]`：仅考虑生成在 u 子树内的药水，最多能让多少次遍历成功拿到药水。

叶子容量为 1；非叶子容量是所有孩子容量之和。

对于非叶子 u，孩子子树互不相交，各自的最优答案可以相加。当前节点的药水可以使用任意尚未分配的后代叶子，但总数不能超过子树的叶子容量：

$$
\boxed{dp[u]=\min\left(leaves[u],\ pot[u]+\sum_{v\text{ 为 u 的孩子}}dp[v]\right)}.
$$

叶子也适用同一公式：没有孩子，`dp[u]=min(1,pot[u])`。

### 4. 为什么这个上界能达到？

先采用每个孩子子树的最优分配，它们不会互相抢叶子。再把 u 上的药水分配给剩余叶子。能增加的数量恰好受“本地药水数量”和“剩余叶子容量”限制，因此取最小值就能达到。

### 5. 计算顺序与完整代码

父亲依赖孩子，必须先完成孩子。课堂上可以先画树、口头按叶子到根计算；下面使用显式栈记录父亲先于孩子的顺序，再倒序计算，避免深链递归风险。

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> spawn(n);
    for (int &u : spawn) cin >> u;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int leafCount = 0;
    for (int u = 2; u <= n; u++) {
        if (adj[u].size() == 1) leafCount++;
    }
    // 只进行 leafCount 次遍历，因此只会出现前 leafCount 瓶药水。
    vector<int> pot(n + 1, 0);
    for (int i = 0; i < leafCount; i++) pot[spawn[i]]++;
    vector<int> parent(n + 1, 0), order;
    stack<int> st;
    st.push(1);
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push(v);
        }
    }
    vector<int> leaves(n + 1, 0), dp(n + 1, 0);
    for (int i = int(order.size()) - 1; i >= 0; i--) {
        int u = order[i];
        int childAnswer = 0;
        bool isLeaf = true;
        for (int v : adj[u]) {
            if (parent[v] != u) continue;
            isLeaf = false;
            leaves[u] += leaves[v];
            childAnswer += dp[v];
        }
        if (isLeaf) leaves[u] = 1;
        dp[u] = min(leaves[u], pot[u] + childAnswer);
    }
    cout << dp[1] << '\n';
}
```

时间、空间均为 O(N)。`order` 不是 DP 状态，它只提供一个“倒过来后孩子先于父亲”的处理顺序。

官方样例有 3 个根外叶子，只考虑前三次药水。它们都生成在节点 3 的子树内，而该子树只有 2 片叶子，因此最多收集 2 瓶。

## 十、滚动数组、初值与复杂度

### 1. 滚动数组优化的是空间

若第 i 层只依赖第 i−1 层，可以只保存两层：

```cpp
auto next = dp; // 仅当“原状态直接保留”确实是一种合法转移时使用
// 从旧 dp 读状态，向 next 写本轮结果。
dp.swap(next);
```

不要机械复制：HPS 每轮必须增加一场比赛，所以先把 `next` 设为负无穷，再写合法转移；不能直接保留上一轮的状态作为“本轮不比赛”。

分层读写时，枚举同层状态的顺序通常不影响结果。原地覆盖时，需要重新分析依赖，例如 0-1 背包常倒序枚举容量；不能把所有 DP 都写成正序或都写成倒序。

### 2. 初始化随状态含义变化

| 状态含义 | 常见初值 | 原因 |
| --- | --- | --- |
| 最小代价 | 不可达为 INF，起点为 0 | 防止不存在的方案参与取最小值 |
| 最大收益 | 不可达为负无穷，合法起点为 0 | 防止把非法状态当成收益为 0 的方案 |
| 方案数 | 全部为 0，空方案或起点按题意设为 1 | 不能把“什么都没做”重复计算 |
| 可达性 | 全部 false，合法起点 true | 表达是否存在方案 |
| 最低需求 | 根据任务完成后的合法资源量设边界 | Moorbles 的最终需求为 1，而不是 0 |

`memset(dp,0x3f,...)` 只适用于合适的整数数组初始化。给 `double` 数组设置大数请用赋值或 `fill`，不要把逐字节填充理解成给每个元素赋同一个数。

### 3. 复杂度怎么数？

$$
\text{总时间}\approx\text{状态个数}\times\text{每个状态尝试的转移数}+\text{预处理时间}
$$

***

## 选学：序列与字符串 DP 基础

这一节保留原稿的经典模型，用于练习状态设计。它们不是本课银组真题主线，不必一次讲完，也不要把通用字符串计数模板等同于银组考点清单。

### 1. LIS：必须以当前位置结尾

最长严格递增子序列允许跳过元素，但必须保持原相对顺序。

`dp[i]` 表示以 `a[i]` 结尾的 LIS 长度，初值全为 1：

$$
dp[i]=1+\max\{dp[j]\mid j<i,\ a[j]<a[i]\}.
$$

若没有合法 j，则为 1。最终答案为 `max(dp)`，不一定是 `dp[n-1]`。

```cpp
int lisLength(const vector<int> &a) {
    int n = int(a.size()), answer = 0;
    vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);
        }
        answer = max(answer, dp[i]);
    }
    return answer;
}
```

时间 O(N^2)，空间 O(N)。O(N log N) 的 `tails + lower_bound` 写法属于进一步优化：`tails[len-1]` 是该长度递增子序列的最小结尾，`tails` 本身不一定就是原序列的一条实际子序列。

### 2. LCS：两个前缀的最长公共子序列

`dp[i][j]` 表示 A 的前 i 个字符与 B 的前 j 个字符的最长公共子序列长度。

$$
dp[i][j]=
\begin{cases}
dp[i-1][j-1]+1,&A[i-1]=B[j-1],\\
\max(dp[i-1][j],dp[i][j-1]),&A[i-1]\ne B[j-1].
\end{cases}
$$

空串对应第 0 行和第 0 列，全为 0。答案是 `dp[n][m]`，时间 O(nm)。例如 `ACDBE` 与 `ABCDE` 的 LCS 长度为 4，可以取 `ACDE`。

### 3. 匹配方案数：与“最大份数”不同

统计 T 作为 S 的子序列出现多少次，按所选下标方案区分。

`dp[i][j]` 表示 S 的前 i 个字符中，选出 T 的前 j 个字符的方案数：

$$
dp[i][j]=dp[i-1][j]+[S[i-1]=T[j-1]]\cdot dp[i-1][j-1].
$$

空目标只有一种方案，所以 `dp[i][0]=1`；没有源字符却要匹配非空目标时为 0。时间 O(nm)。例如 `S=babgbag`、`T=bag` 的答案是 5。

题目可能要求取模。即使用 `long long`，方案数仍可能溢出；不能把返回类型改成 `int` 后默默丢掉高位。

### 4. 不同子序列：相同字符串只算一次

`f[i]` 表示前 i 个字符能形成的不同子序列数，包含空串。

- 当前字符首次出现：`f[i]=2*f[i-1]`。
- 上次出现在 1-based 位置 p：`f[i]=2*f[i-1]-f[p-1]`，减去重复产生的子序列。

初值 `f[0]=1`，如果要求非空子序列，最后减去 1。比如 `aaa` 的不同子序列为：空串、`a`、`aa`、`aaa`，一共 4 个，而按下标选择有 8 种。

### 5. 编辑距离：先对齐两个前缀

`dp[i][j]` 表示把 A 的前 i 个字符变成 B 的前 j 个字符所需的最少插入、删除、替换次数。

- 末尾相同：`dp[i][j]=dp[i-1][j-1]`。
- 末尾不同：`1+min(dp[i-1][j],dp[i][j-1],dp[i-1][j-1])`。
- 边界：`dp[i][0]=i`、`dp[0][j]=j`。

时间 O(nm)，可滚动数组优化空间。它与 LCS 的状态外形相似，但目标、转移和边界不同，不能只凭数组维数套公式。

## 不要把这些题混成同一种 DP

原稿中的以下真题仍然值得做，但应明确 DP 在其中承担的角色。

| 银组真题 | 更准确的课堂定位 | 与本课的联系 |
| --- | --- | --- |
| [Barn Tree，2022 December](https://usaco.org/index.php?page=viewproblem2&cpid=1254) | 子树盈亏汇总与合法操作构造 | `balance[u]=h[u]-average+sum(balance[child])` 是后序递推；还要安排搬运顺序，不能只算子树和就结束。 |
| [Field Day，2023 US Open](https://usaco.org/index.php?page=viewproblem2&cpid=1327) | 位掩码建模；可用按位距离 DP 或多源 BFS | 官方有两种相近的组织方式。用 BFS 时，`dist[mask]` 是最短距离；用 DP 时，需要明确“已经处理过哪些比特”的阶段，不能只凭 mask 下标认成典型选取子集的 DP。 |
| [The 'Winning' Gene，2024 US Open](https://usaco.org/index.php?page=viewproblem2&cpid=1424) | LCP 预处理辅助字符串比较与计数 | `lcp[i][j]=(s[i]==s[j] ? 1+lcp[i+1][j+1] : 0)` 是二维 DP，但只解决全题中的比较子问题，不是完整解法。 |
| [Ski Slope，2025 US Open](https://usaco.org/index.php?page=viewproblem2&cpid=1520) | 树上路径信息预处理与查询 | 从父亲继承总收益、保留最大的 11 个难度，之后还需按勇气值组织查询；不是本课“孩子推父亲”的子树最优分配。 |

### Field Day 的两种视角

将两支队伍的差异看成汉明距离。对一个询问 x，设 `all=(1<<C)-1`，则：

$$
\max_y distance(x,y)=C-\min_y distance(x\mathbin{\oplus}all,y).
$$

先求每个状态到最近已有队伍的距离，再查询 x 的逐位取反状态即可。

- 图论视角：每次翻转一位是一条无权边，以全部已有队伍为源做多源 BFS。
- DP 视角：初始只允许距离为 0 的源队伍；逐层允许翻转第 j 位，`next[mask]=min(dist[mask],dist[mask^(1<<j)]+1)`。按阶段处理每一位，最后得到全部汉明距离的最小值。

两种方法都可达 O(C*2^C+NC) 时间。它说明同一道题可以有不同的状态组织方式，不能把其中一种方法的标签强加给所有解法。此题作为位运算与状态建模拓展，不要求先学完所有状态压缩 DP 再学本课主线。

### LCP 与 LCS 再区分

- LCP：从两个指定起点出发，连续相同的前缀有多长。
- LCS：允许跳过字符，两个字符串的最长公共子序列有多长。
- Pareidolia：统计所有子串内能拼出多少份目标词的最大值之和，与以上两者也不同。

## 分层练习

| 层次 | 题目 | 训练目标 |
| --- | --- | --- |
| 基础必做 | 爬楼梯；Frog 1 | 从递归到状态，区分求和与取最小值 |
| 状态设计 | HPS 银组 | 增加必要信息，滚动数组隔离两层 |
| 状态设计 | Snow Boots 银组 | 二维可达性、合法转移、计算顺序 |
| 一维综合 | Moorbles 银组 | 最低需求倒推，DP 辅助字典序贪心 |
| 字符串综合 | Pareidolia 银组 | 贪心匹配、按左端点合并、后缀 DP |
| 网格综合 | Following Directions 银组 | DAG 传播与修改后的增量维护 |
| 树形入门 | Potion Farming 银组 | 子树容量、孩子贡献、可达上界的证明 |
| 选学 | LIS、LCS、编辑距离、子序列计数 | 比较不同状态含义和边界，不要求一节课全部完成 |
| 综合拓展 | Barn Tree、The 'Winning' Gene、Ski Slope | 识别递推子步骤与全题其他算法的分工 |
