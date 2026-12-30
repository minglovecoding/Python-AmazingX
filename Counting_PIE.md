## 📚计数与容斥

## 一、学习路线：

组合计数的目标，是在不能逐个枚举答案时，利用分类、分步、对称、补集或容斥，直接算出方案数。

先说清楚“一个方案是什么”，再决定用什么公式。

## 二、计数之前，先问四个问题

### 1. 顺序是否重要？

从 A、B、C 中选两人：

- 选一个两人小组：AB 与 BA 是同一个方案，共 3 种。
- 选队长和副队长：AB 与 BA 不同，共 6 种。

不要看到“选两个”就直接写 `n*(n-1)/2`。

### 2. 能否重复选择？

| 选择规则 | 方案数 |
| --- | --- |
| n 个不同对象，选 k 个、不重复、顺序重要 | A_n^k=n!/(n-k)! |
| n 个不同对象，选 k 个、不重复、顺序不重要 | C(n, k) = n! / (k! * (n-k)!) |
| k 个有区别的位置，每个可选 n 种、允许重复 | n^k |
| 从 n 类中选 k 个、允许重复、只看每类数量 | C(n+k-1, k) = (n+k-1)! / (k! * (n-1)!) |

最后一种是可重复组合，后面用隔板法解释。不能把“相同种类”与“两个不同个体恰好属性相同”混为一谈。

### 3. 对象是否有身份？

两头身高相同的牛，在 Just Stalling 中仍然是不同的牛；两个高度相同的牛棚，也仍然是不同位置。

排序只改变处理顺序，不会让这些对象失去身份。不要因此把答案除以相同身高的阶乘。

### 4. 是否包含空方案？

- 所有子集个数为 $2^n$，包含空集。
- 非空子集个数为 $2^n-1$。
- Rectangular Pasture 明确要求计入空集。
- 容斥公式枚举空的坏事件子集时，其贡献是整个全集，不是 0。

## 三、加法原理与乘法原理

### 1. 加法原理：分成互不相交的类别

某个方案可以按一种唯一归属分类，答案就是各类数量之和。

例如从 4 名男生和 3 名女生中选 1 人，共 `4+3=7` 种。

如果不同类别会重叠，不能直接相加，后面就需要去重或容斥。

### 2. 乘法原理：按步骤完成一个方案

第一步有 a 种选择，每一种选择之后第二步都有 b 种选择，共 ab 种。

如果第二步的选择数依赖第一步选择了谁，就应写成：

$$
\text{总方案数}=\sum_{\text{第一步选择 }x}\text{后续可行方案数}(x).
$$

**乘法原理不要求操作在概率意义上独立。** 真正需要检查的是：分步能否唯一还原完整方案，以及每个分支的后续数量是否正好如公式所写。

### 3. 真题：Just Stalling

**题目：** [2021 January Bronze — Just Stalling](https://usaco.org/index.php?page=viewproblem2&cpid=1085)

N 头牛分别有身高，每个牛棚有高度上限。每头牛住不同的牛棚，身高不能超过上限。求安排数量，N≤20。

#### 从暴力到乘法

暴力枚举每头牛住哪个牛棚，会有最多 N! 种排列。

将牛按身高从高到低处理。轮到第 i 头牛，使用 0-based 下标：

- 能容纳它的牛棚共有 `eligible` 个。
- 前面已经安排的 i 头牛都不比它矮。
- 因此前面占用的每个棚，都一定能容纳当前这头牛。
- 当前可选棚数恒为 `eligible-i`，不取决于之前具体用了哪些棚。

所以每一步可以直接相乘。这里排序的作用是让“已占用的棚都属于当前可选集合”成立。

#### 手推样例

牛身高为 `[1,2,3,4]`，牛棚上限为 `[2,4,3,4]`。按牛身高 `4,3,2,1` 处理：

| 当前身高 | 能容纳它的棚数 | 已占棚数 | 本步选择数 |
| --- | --- | --- | --- |
| 4 | 2 | 0 | 2 |
| 3 | 3 | 1 | 2 |
| 2 | 4 | 2 | 2 |
| 1 | 4 | 3 | 1 |

答案为 `2*2*2*1=8`。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> cow(n), stall(n);
    for (int &x : cow) cin >> x;
    for (int &x : stall) cin >> x;
    sort(cow.rbegin(), cow.rend());
    ll answer = 1;
    for (int i = 0; i < n; i++) {
        int eligible = 0;
        for (int limit : stall) {
            if (limit >= cow[i]) eligible++;
        }
        int choices = eligible - i;
        if (choices <= 0) {
            answer = 0;
            break;
        }
        answer *= choices;
    }
    cout << answer << '\n';
}
```

时间 O(N^2)，空间 O(N)。这里 N≤20，答案不超过 20!，可以放入有符号 `long long`。它不是“看到安排就套 N!”：高度限制改变了每一步可选数量。

## 四、组合数：先理解，再选择计算方法

### 1. 为什么排列除以 k! 得到组合？

先有序选 k 个对象，共 $A_n^k$ 种。同一个无序集合会因内部排列被计算 k! 次，因此：

$$
\boxed{\binom nk=\frac{n!}{k!(n-k)!}}.
$$

常用边界：

$$
\binom n0=\binom nn=1,\qquad 0!=1.
$$

约定当 `k<0`、`k>n` 或 `n<0` 时，组合数为 0；这是处理越界项的计数约定，不是在求负数阶乘。

### 2. Pascal 递推：按“选不选最后一个”分类

$$
\boxed{\binom nk=\binom{n-1}{k-1}+\binom{n-1}{k}}.
$$

- 选最后一个：还要从前 n−1 个里选 k−1 个。
- 不选最后一个：从前 n−1 个里选 k 个。

两类互不重叠且覆盖全部方案。这也是一个典型的计数 DP。

下面是自编基础练习：输入 Q 个 `(n,k)`，其中 `0<=n,k<=2000`，输出组合数模 10^9+7。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    vector<pair<int, int>> queries(q);
    int limit = 0;
    for (auto &[n, k] : queries) {
        cin >> n >> k;
        limit = max(limit, n);
    }
    // 教学约定：0 <= n <= 2000，0 <= k <= 2000。
    vector<vector<ll>> choose(limit + 1, vector<ll>(limit + 1, 0));
    choose[0][0] = 1;
    for (int n = 1; n <= limit; n++) {
        choose[n][0] = choose[n][n] = 1;
        for (int k = 1; k < n; k++) {
            choose[n][k] = (choose[n - 1][k - 1] + choose[n - 1][k]) % MOD;
        }
    }
    for (auto [n, k] : queries) {
        cout << (k > n ? 0 : choose[n][k]) << '\n';
    }
}
```

设所有查询的最大 n 为 M，预处理 O(M^2)，每次查询 O(1)，空间 O(M^2)。Pascal 递推只用加法，模数为合数时也能使用。

### 3. 分组计数中为什么会出现 C(cnt,2)？

若某类共有 cnt 个不同对象，选出一对不同对象：

$$
\binom{cnt}{2}=\frac{cnt(cnt-1)}2.
$$

```cpp
long long pairs = 1LL * cnt * (cnt - 1) / 2;
```

先乘 `1LL`，让乘法按 `long long` 进行。不是最后把已经溢出的 `int` 结果再转换。

后面的 Cowpatibility 正是统计“包含同一特征子集的牛”，再对其数量取组合数。

## 五、补集计数与两集合容斥

### 1. 补集计数

$$
\boxed{\text{合法方案}=\text{全部方案}-\text{不合法方案}}.
$$

当“至少一个满足”不好直接计算时，可以考虑“一个都不满足”。

例如长为 k 的字符串，每个位置有 q 种字符，至少出现一次 A：

$$
q^k-(q-1)^k.
$$

### 2. 两集合容斥

$$
\boxed{|A\cup B|=|A|+|B|-|A\cap B|}.
$$

属于交集的对象在前两项中被算了两次，因此减去一次。这里的减法不是删除所有交集对象，而是修正其重复次数。

### 3. 真题：Hoof Paper Scissors Minus One

**题目：** [2025 US Open Bronze — Hoof Paper Scissors Minus One](https://usaco.org/index.php?page=viewproblem2&cpid=1515)

每头牛左右手各亮出一个符号，之后各自选择一个使用。给定对手的两个符号 x、y，计算自己的多少种有序手势对 `(L,R)` 能保证获胜。

#### 先找出“好符号”

一个好符号必须能同时战胜 x、y。设好符号数为 k。

自己的两只手中只要有一只拿着好符号，就能直接使用它，保证胜利。

如果两只手都不是好符号，就无法选出一个能保证获胜的符号。双方是在亮出左右手之后，各自选定最终使用的符号；不能等对手选定之后，再改变自己的选择。

因此，判断标准是“存在一个自己的符号，能够战胜对手的所有选择”，而不是“对手的每个选择，都各有一种应对”。

#### 两种计数方式

补集法：全部有序手势对为 N^2。两只手都没有好符号，有 `(N-k)^2` 种：

$$
\boxed{answer=N^2-(N-k)^2}.
$$

容斥法：A 表示左手为好符号，B 表示右手为好符号：

$$
|A|=kN,\quad |B|=Nk,\quad |A\cap B|=k^2.
$$

$$
answer=2Nk-k^2.
$$

两式相等。左右手有区别，而且两手可以相同，所以不能用 C(N,2)。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<char>> beat(n, vector<char>(n, false));
    for (int i = 0; i < n; i++) {
        string row;
        cin >> row;
        for (int j = 0; j <= i; j++) {
            if (row[j] == 'W') beat[i][j] = true;
            if (row[j] == 'L') beat[j][i] = true;
        }
    }
    while (m--) {
        int x, y;
        cin >> x >> y;
        x--; y--;
        int good = 0;
        for (int g = 0; g < n; g++) {
            if (beat[g][x] && beat[g][y]) good++;
        }
        cout << 1LL * n * n - 1LL * (n - good) * (n - good) << '\n';
    }
}
```

输入胜负表只提供下三角。若 i 胜 j，则记录 `beat[i][j]`；若 i 负于 j，则记录 `beat[j][i]`。时间 O(N^2+NM)，空间 O(N^2)。

样例中 N=3，对手亮 `(1,1)` 时，好符号只有 2，答案为 `3^2-2^2=5`；对手亮 `(1,2)` 时，没有好符号，答案为 0。

## 六、银组真题：MooBuzz，先计数再二分

**题目：** [2019 December Silver — MooBuzz](https://usaco.org/index.php?page=viewproblem2&cpid=966)

从 1 开始数数，3 或 5 的倍数不报数字，只说 Moo。求第 N 个真正报出的数字。

### 1. 固定上界 x，计算合法数字数量

设坏集合 A 为 3 的倍数，B 为 5 的倍数，两者交集是 15 的倍数：

$$
\boxed{count(x)=x-\left\lfloor\frac x3\right\rfloor-\left\lfloor\frac x5\right\rfloor+\left\lfloor\frac x{15}\right\rfloor}.
$$

不要减去两次 15 的倍数。比如 x=15，合法数字为 `1,2,4,7,8,11,13,14`，共 8 个。

### 2. 转为二分答案

`count(x)` 随 x 单调不减。因此找最小的 x，使 `count(x)>=N`。

二分上界取 `15*N`：其中恰好有 `8*N` 个合法数字，必然覆盖第 N 个。这里使用 `long long`，因为二分上界可能超过 int。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll countNumbers(ll x) {
    return x - x / 3 - x / 5 + x / 15;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    ll low = 1, high = 15 * n;
    while (low < high) {
        ll mid = low + (high - low) / 2;
        if (countNumbers(mid) >= n) high = mid;
        else low = mid + 1;
    }
    cout << low << '\n';
}
```

时间 O(log N)，额外空间 O(1)。样例 N=4，答案为 7。

### 3. 还可以利用周期

每 15 个整数中固定有 8 个合法数字。第 N 个合法数字也可以直接求：

```cpp
int offset[8] = {1, 2, 4, 7, 8, 11, 13, 14};
long long answer = 15 * ((n - 1) / 8) + offset[(n - 1) % 8];
```

这题不强制容斥加二分。本课使用该解法，是为了练习“计数函数 → 单调判定 → 第 N 个对象”的通用建模。

***


## 容斥：从两个集合推广到多个集合

**容斥原理，就是通过“先加、再减去重复部分”，做到不重不漏地计数**。

例如，一个班里：

- 喜欢篮球的有 20 人。
- 喜欢足球的有 15 人。
- 两种都喜欢的有 8 人。

问：至少喜欢其中一种运动的有多少人？

直接算 `20+15=35`，会把“两种都喜欢”的 8 人算两次，因此需要减去一次：20+15-8=27

用集合表示就是：

$$
{|A\cup B|=|A|+|B|-|A\cap B|}
$$

### 三个集合

<img src="./images/PIE.png" alt="PIE" style="zoom: 33%;" />
$$
|A\cup B\cup C|=|A|+|B|+|C|-|A\cap B|-|A\cap C|-|B\cap C|+|A\cap B\cap C|.
$$

例如 1 到 30 中，至少被 2、3、5 之一整除：

$$
15+10+6-5-3-2+1=22.
$$

因此统计“至少满足一个条件”的数量时，可以记作：**单个集合相加，两两交集相减，三个交集相加……交替进行。**

## ACM真题：[Four-tuples](https://ac.nowcoder.com/acm/contest/123/F)

### 1. 题意

给定四个整数区间：
$$
 x_1\in[l_1,r_1],\quad x_2\in[l_2,r_2],\quad x_3\in[l_3,r_3],\quad x_4\in[l_4,r_4]. 
$$
从每个区间各选一个整数，要求：
$$
 x_1\ne x_2,\quad x_2\ne x_3,\quad x_3\ne x_4,\quad x_4\ne x_1. 
$$
求合法的**有序四元组**数量，并对 \(10^9+7\) 取模。

注意，允许：
$$
x_1=x_3,\qquad x_2=x_4. 
$$
 例如四个区间都是 \([1,2]\)，合法方案只有：

```
(1,2,1,2)
(2,1,2,1)
```

答案是 **2**。

下面用环表示四条相邻约束：

```mermaid
flowchart LR
    a["x1"] --- b["x2"]
    b --- c["x3"]
    c --- d["x4"]
    d --- a
```

### 2. 为什么想到容斥？

没有不等限制时，四个变量可自由选择：

$$
U=d_1d_2d_3d_4,\qquad d_i=r_i-l_i+1.
$$

“四条不等式同时成立”不好直接计数，但违反其中一条，就变成两个变量相等。相等条件可以用区间交集轻松计算，因此定义四个坏事件：

$$
A_1:\ x_1=x_2,\quad A_2:\ x_2=x_3,\quad A_3:\ x_3=x_4,\quad A_4:\ x_4=x_1.
$$

答案就是：
$$
\boxed{
合法数
=
总数
-\sum单事件
+\sum双事件交集
-\sum三事件交集
+四事件交集
}
$$

$$
U-\sum|A_i|+\sum_{i<j}|A_i\cap A_j|-\sum_{i<j<k}|A_i\cap A_j\cap A_k|+|A_1\cap A_2\cap A_3\cap A_4|.
$$

四个事件只有 16 个子集，不需要枚举区间中的每一个数。

### 3. 相等变量怎样计数？

记：

$$
I_S=\max\left(0,\min_{i\in S}r_i-\max_{i\in S}l_i+1\right).
$$

表示 S 中所有变量取同一个数时，有多少个可选整数值。例如：

$$
I_{12}=|[l_1,r_1]\cap[l_2,r_2]|.
$$

因为是整数闭区间，要有 `+1`；如果区间不相交，必须截断为 0。

### 4. 分层展开四集合容斥

#### 第一层：四个单事件

$$
S_1=I_{12}d_3d_4+I_{23}d_1d_4+I_{34}d_1d_2+I_{14}d_2d_3.
$$

例如 `x1=x2`，两个变量合用一个交集取值，x3、x4 仍然自由。

#### 第二层：六个双事件

| 类型     | 事件组合    | 推出的条件               |
| -------- | ----------- | ------------------------ |
| 相邻事件 | \(A_1,A_2\) | \(x_1=x_2=x_3\)          |
| 相邻事件 | \(A_2,A_3\) | \(x_2=x_3=x_4\)          |
| 相邻事件 | \(A_3,A_4\) | \(x_1=x_3=x_4\)          |
| 相邻事件 | \(A_4,A_1\) | \(x_1=x_2=x_4\)          |
| 相对事件 | \(A_1,A_3\) | \(x_1=x_2\)，\(x_3=x_4\) |
| 相对事件 | \(A_2,A_4\) | \(x_2=x_3\)，\(x_4=x_1\) |

因此：

$$
S_2=I_{123}d_4+I_{234}d_1+I_{134}d_2+I_{124}d_3+I_{12}I_{34}+I_{23}I_{14}.
$$

#### 第三、四层：为什么最后是 −3？

在四边形环上选任意三条等式，四个变量已经全部连通，都会推出：

$$
x_1=x_2=x_3=x_4.
$$

三事件共有 C(4,3)=4 项，每项都是 I_1234；四事件还有一项，也为 I_1234。

所以最后两层合计：

$$
-4I_{1234}+I_{1234}=-3I_{1234}.
$$

最终得到：

$$
\boxed{answer=d_1d_2d_3d_4-S_1+S_2-3I_{1234}}.
$$

### 5. 代码如何实现？

有两种写法：

- **直接展开公式**：计算需要的区间交集长度，再代入上式。常数小，适合提交。
- **枚举事件子集**：枚举四个坏事件的 \(2^4=16\) 种选择，用并查集合并必须相等的变量，各组交集长度相乘；选中事件数为偶数就加，为奇数就减。

```c++
//sol1
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll l[5], r[5];

// 求指定几个区间的交集长度
ll intersect(const vector<int>& ids) {
    ll left = 1, right = 1000000000;
    for (int i : ids) {
        left = max(left, l[i]);
        right = min(right, r[i]);
    }
    return max(0LL, right - left + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        ll d[5];
        for (int i = 1; i <= 4; i++) {
            cin >> l[i] >> r[i];
            d[i] = r[i] - l[i] + 1;
        }
        // 两个区间的交集
        ll I12 = intersect({1, 2});
        ll I23 = intersect({2, 3});
        ll I34 = intersect({3, 4});
        ll I14 = intersect({1, 4});
        // 三个、四个区间的交集
        ll I123 = intersect({1, 2, 3});
        ll I234 = intersect({2, 3, 4});
        ll I134 = intersect({1, 3, 4});
        ll I124 = intersect({1, 2, 4});
        ll I1234 = intersect({1, 2, 3, 4});
        // 不考虑限制的总方案数，逐次取模防止溢出
        ll total = d[1] * d[2] % MOD;//long long 也有上限，约为9.22*10^18
        total = total * d[3] % MOD; 
        total = total * d[4] % MOD;
        // 单事件：某一对相邻变量相等
        ll S1 = (
            I12 * d[3] % MOD * d[4] % MOD
            + I23 * d[1] % MOD * d[4] % MOD
            + I34 * d[1] % MOD * d[2] % MOD
            + I14 * d[2] % MOD * d[3] % MOD
        ) % MOD;

        // 双事件：四种“三个变量相等” + 两种“两组分别相等”
        ll S2 = (
            I123 * d[4] % MOD
            + I234 * d[1] % MOD
            + I134 * d[2] % MOD
            + I124 * d[3] % MOD
            + I12 * I34 % MOD
            + I23 * I14 % MOD
        ) % MOD;

        // 三事件减四次，四事件加一次，合计减去 3 倍
        ll answer = (total - S1 + MOD) % MOD;
        answer = (answer + S2) % MOD;
        answer = (answer - 3 * I1234 % MOD + MOD) % MOD;
        cout << answer << '\n';
    }
    return 0;
}
```

> 枚举选中的坏事件，合并必须相等的变量，各组区间交集长度相乘，再按事件数量的奇偶加减。

```c++
//sol2:枚举事件子集 + 并查集
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1000000007;

struct DSU {
    int parent[4];

    DSU() {
        iota(parent, parent + 4, 0);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        parent[x] = y;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        ll l[4], r[4];
        for (int i = 0; i < 4; i++) {
            cin >> l[i] >> r[i];
        }

        ll answer = 0;

        // 四个坏事件：
        // 第 0 位：x1=x2；第 1 位：x2=x3
        // 第 2 位：x3=x4；第 3 位：x4=x1
        for (int mask = 0; mask < 16; mask++) {
            DSU dsu;
            int selected = 0;

            // 合并被选中事件要求相等的变量
            for (int i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    dsu.unite(i, (i + 1) % 4);
                    selected++;
                }
            }

            ll left[4], right[4];
            fill(left, left + 4, 1LL);
            fill(right, right + 4, 1000000000LL);

            // 同一组变量必须取相同值，求对应区间交集
            for (int i = 0; i < 4; i++) {
                int root = dsu.find(i);
                left[root] = max(left[root], l[i]);
                right[root] = min(right[root], r[i]);
            }

            // 各组可以独立选值，交集长度相乘
            ll ways = 1;
            for (int i = 0; i < 4; i++) {
                if (dsu.find(i) == i) {
                    ll length = max(0LL, right[i] - left[i] + 1);
                    ways = ways * length % MOD;
                }
            }

            // 合法数：总数 - 单事件 + 双事件 - 三事件 + 四事件
            if (selected % 2 == 0) {
                answer = (answer + ways) % MOD;
            } else {
                answer = (answer - ways + MOD) % MOD;
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
```

## 金组真题：Cowpatibility，子集频次容斥

**题目：** [2018 December Gold — Cowpatibility](https://usaco.org/index.php?page=viewproblem2&cpid=862)

N 头牛，每头牛喜欢 5 种不同口味。若两头牛至少有一种共同口味，则兼容。求不兼容的无序奶牛对数，N≤50000。

### 1. 正难则反

$$
\boxed{\text{不兼容对数}=\binom N2-\text{兼容对数}}.
$$

直接枚举每对牛，需要 O(N^2) 次比较。改为按共同口味计数：某口味有 c 头牛喜欢，就产生 C(c,2) 对。

但一对牛可能同时共有多个口味，单独累加会重复，必须容斥。

### 2. 事件的全集是什么？

本题全集是“无序的两头不同奶牛组成的对”。对每种口味 f，事件 A_f 表示这一对牛都喜欢 f。

对口味子集 S，设 `frequency[S]` 为喜欢 S 中**所有口味**的牛数。它们任取两头，都属于对应事件交集，所以该项为：

$$
\binom{frequency[S]}2.
$$

因此：

$$
\text{兼容对数}=\sum_{S\ne\varnothing}(-1)^{|S|+1}\binom{frequency[S]}2.
$$

只要求包含 S，不是“恰好只喜欢 S”。每头牛当然还喜欢它剩下的口味。

### 3. 口味 ID 到 10^6，怎么枚举子集？

不枚举全部口味的所有子集。每头牛只喜欢 5 种口味，它能贡献的非空子集只有：

$$
2^5-1=31.
$$

只生成这些真实出现的子集，用 map 统计。任何可能对答案有贡献的特征子集，都至少被某头牛列出；没有牛包含的子集，频次为 0，可以忽略。

### 4. 为什么一对牛最终只计一次？

假设它们有 k 种共同口味：

$$
\binom k1-\binom k2+\binom k3-\cdots+(-1)^{k+1}\binom kk=1\quad(k\ge1).
$$

没有共同口味时 k=0，不会出现在任何非空交集项中，贡献 0。

例如共有 3 种口味，会被计算 `3-3+1=1` 次。这就是容斥消除重复的原因。

### 5. 如何统一子集的表示？

每头牛的 5 种口味先排序。对子集，把选中的口味按升序放到长度为 5 的数组前面，剩下用 0 填充。

例如口味集合 `{7,2}` 表示成 `[2,7,0,0,0]`。原题口味 ID 都是正整数，所以 0 可以安全作为填充标记。

```cpp
map<array<int, 5>, int> frequency;
```

键是规范化后的口味子集，值是包含这个子集的牛数。map 按数组逐项比较；它不要求手写新的比较函数。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    //freopen("cowpatibility.in","r",stdin);
    //freopen("cowpatibility.out","w",stdout);

    int n;
    cin >> n;
    map<array<int, 5>, int> frequency;
    for (int i = 0; i < n; i++) {
        array<int, 5> flavor;
        for (int &x : flavor) cin >> x;
        sort(flavor.begin(), flavor.end());
        for (int mask = 1; mask < (1 << 5); mask++) {
            array<int, 5> key{};
            int used = 0;
            for (int j = 0; j < 5; j++) {
                if (mask & (1 << j)) key[used++] = flavor[j];
            }
            frequency[key]++;
        }
    }
    ll answer = 1LL * n * (n - 1) / 2;
    for (const auto &[key, count] : frequency) {
        int size = 0;
        for (int x : key) {
            if (x != 0) size++;
        }
        ll pairs = 1LL * count * (count - 1) / 2;
        // 兼容对数是奇数大小子集加、偶数大小子集减。
        // 答案要减去兼容对数，因此这里的符号相反。
        if (size % 2 == 1) answer -= pairs;
        else answer += pairs;
    }
    cout << answer << '\n';
}
```

设 D 为出现的不同非空口味子集数，`D<=31N`。使用本课 map 写法，时间 O(31N log D)，每次比较最多 5 个整数，空间 O(D)。不要把 map 插入当成 O(1)；使用散列表时才讨论平均常数查询，而且需要正确的键与哈希。

原题不要求取模，答案使用 `long long`。程序从总对数开始，直接减去兼容对数，因此它的符号是“奇数大小子集减、偶数大小子集加”。

| 对比项 | Four-tuples | Cowpatibility |
| --- | --- | --- |
| 一个方案 | 四个带位置的整数 | 一对无序奶牛 |
| 事件 | 相邻变量相等 | 两头牛共同喜欢某口味 |
| 交集数量 | 等式分组后，各组区间交集长度相乘 | 共同包含特征子集的牛数取 C(cnt,2) |
| 控制枚举规模 | 只有 4 个坏事件 | 每头牛只有 5 个特征，只生成 31 个非空子集 |
| 最后目标 | 所有坏事件都不发生 | 所有“共同口味”事件都不发生 |

它们的共同主线都是：找到容易计算交集的事件，再修正重复；交集如何计算，要由具体题意决定。

- 2022 US Open Gold - [Pair Programming](https://usaco.org/index.php?page=viewproblem2&cpid=1234)

## 课后真题与分课建议

| 层次 | 题目 | 本题考察点 |
| --- | --- | --- |
| 铜组基础 | [Just Stalling](https://usaco.org/index.php?page=viewproblem2&cpid=1085) | 排序让每步选择数固定，乘法计数 |
| 铜组基础 | [Team Tic Tac Toe，2018 US Open](https://usaco.org/index.php?page=viewproblem2&cpid=831) | 统计不同获胜个体或两人组，而不是获胜线条数；规范化去重 |
| 铜组综合 | [Hoof Paper Scissors Minus One](https://usaco.org/index.php?page=viewproblem2&cpid=1515) | 有序对、补集、两事件容斥 |
| 银组入门 | [MooBuzz](https://usaco.org/index.php?page=viewproblem2&cpid=966) | 整除容斥与第 N 个合法数 |
| 银组综合 | [Rectangular Pasture](https://usaco.org/index.php?page=viewproblem2&cpid=1063) | 唯一极值表示、乘法原理、二维前缀和 |
| 容斥专项 | [Four-tuples（非 USACO）](https://ac.nowcoder.com/acm/contest/123/F) | 四个等式坏事件、区间交集、−3 项的来源 |
| 金组综合 | [Cowpatibility](https://usaco.org/index.php?page=viewproblem2&cpid=862) | 口味子集频次、C(cnt,2)、容斥 |

***
