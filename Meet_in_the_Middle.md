## 📚Meet-in-the-Middle｜折半搜索

### 1. 为什么要拆成两半？

有 40 个元素，每个元素都可以选或不选。直接 DFS 会枚举大约 **1.1 万亿**个子集。

| 做法 | 最大规模下要枚举的子集数 |
|---|---:|
| 40 个元素一起枚举 | 2⁴⁰ ≈ 1.1 万亿 |
| 20 个一组，分别枚举 | 2²⁰ + 2²⁰ ≈ 210 万 |

**问：如果拆完后仍然把每个左半结果和每个右半结果配对，一共要比较多少次？**

答案还是 2²⁰ × 2²⁰ = 2⁴⁰。折半搜索需要同时解决两件事：独立枚举两半，以及快速找到能与当前结果配对的另一半。

### 2. [CSES 1628](https://cses.fi/problemset/task/1628)：一维子集和

给定数组和目标值 `target`，求有多少个下标子集的元素和等于目标值。最多有 40 个元素。

把数组拆成左右两半。对每个左半子集，记它的和为 `s`。右半只需要统计和等于 **`target - s`** 的子集。

### 手算原题样例

数组为 `[1, 2, 3, 2]`，目标为 `5`。拆成 `[1, 2] | [3, 2]`。

| 左半子集（下标从 1 开始） | 左半和 | 右半需要的和 | 匹配的右半子集 |
|---|---:|---:|---|
| ∅ | 0 | 5 | {3, 4} |
| {1} | 1 | 4 | 无 |
| {2} | 2 | 3 | {3} |
| {1, 2} | 3 | 2 | {4} |

答案是 **3**。两个值为 `2` 的元素出现在不同下标，所以可以产生不同的方案。空集也要枚举，否则会漏掉第一行那种完全来自右半的方案。

### 3. CSES：排序后怎么计数？

1. 用 DFS 分别生成两半的子集和并排序。
2. 左指针从左半最小的和出发，右指针从右半最大的和出发。
3. 当前和太小，右半已经是尚未排除的最大值，移动左指针。
4. 当前和太大，左半已经是尚未排除的最小值，移动右指针。
5. 当前和恰好等于目标，数出左右各有多少个相同的值，设为 `p` 和 `q`。加上 `p * q`，跳过这两组重复值。

**课堂提问：** 左半有 3 个和为 2 的子集，右半有 4 个和为 3 的子集，目标为 5。这一对值贡献多少？为什么？

**讲解：** 贡献 12。任意一个左半子集都能和任意一个右半子集拼成唯一的完整下标子集。

**复杂度：** 令 `M = 2^ceil(n/2)`。枚举和扫描为 O(M)，排序为 O(M log M)，空间为 O(M)。

```cpp
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

void enumerate(const vector<ll>& a, int i, int end, ll sum, vector<ll>& sums) {
    if (i == end) {
        sums.push_back(sum);
        return;
    }
    enumerate(a, i + 1, end, sum, sums);  //不选
    enumerate(a, i + 1, end, sum + a[i], sums);  //选
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll target;
    cin >> n >> target;
    vector<ll> a(n);
    for (ll& value : a) cin >> value;

    vector<ll> left, right;
    enumerate(a, 0, n / 2, 0, left);
    enumerate(a, n / 2, n, 0, right);
    sort(left.begin(), left.end());
    sort(right.begin(), right.end());

    int i = 0, j = (int)(right.size()) - 1;
    ll answer = 0;
    while (i < (int)(left.size()) && j >= 0) {
        ll sum = left[i] + right[j];
        if (sum < target) {
            ++i;
        } else if (sum > target) {
            --j;
        } else {
            int nextI = i + 1, nextJ = j - 1;
            while (nextI < (int)(left.size()) && left[nextI] == left[i])
                ++nextI;
            while (nextJ >= 0 && right[nextJ] == right[j])
                --nextJ;
            answer += 1LL * (nextI - i) * (j - nextJ);
            i = nextI;
            j = nextJ;
        }
    }
    cout << answer << '\n';
}
```

### 4. Robot Instructions：二维位移和所选条数

USACO 2022 February Silver  [Problem 2](https://usaco.org/index.php?page=viewproblem2&cpid=1207&lang=zh)

机器人从 `(0, 0)` 出发，每条指令可以选一次或不选，最多 40 条。对每个 `K = 1 … N`，分别求出**恰好选 K 条**且到达目标的方案数。

| | CSES 1628 | Robot Instructions |
|---|---|---|
| 需要匹配的量 | 子集和 `sum` | 位移 `(dx, dy)` |
| 右半需要补上的量 | `target - sum` | `(gx - dx, gy - dy)` |
| 答案如何记录 | 一个总数 | `ans[左半条数 + 右半条数]` |

枚举每个半边子集时，记录 **`(dx, dy, count)`**。合并时先按二维位移匹配，再用 `count` 决定答案加到哪里。同一位移可能由不同条数实现，条数必须保留。

目标是 `(5,10)`。左半 1–3 号指令为 `(-2,0), (3,0), (4,0)`。右半 4–7 号指令为 `(5,0), (0,10), (0,-10), (0,10)`。

| 能配对的左半子集 | 右半需要的位移 | 右半匹配子集 | 对答案的贡献 |
|---|---|---|---|
| ∅ | (5,10) | {4,5}、{4,7}、{4,5,6,7} | ans[2] += 2，ans[4] += 1 |
| {1,2,3} | (0,10) | {5}、{7}、{5,6,7} | ans[4] += 2，ans[6] += 1 |

因此，从 `K=1` 到 `7`，答案依次为 0、2、0、3、0、1、0。

### 把补数查询变成两张表归并

1. 左表存实际位移 `(dx, dy)`。右表把实际位移 `(rx, ry)` 改存为键 `(gx-rx, gy-ry)`。这就是当前右半子集要求左半提供的位移。
2. 两张表按键排序，从小到大扫描。键较小的一侧前进。键相同就取出两边该键的整组记录。
3. 各自统计组内不同条数的频次。左半用 `a` 条有 `p` 种方案，右半用 `b` 条有 `q` 种方案，就累加 `ans[a+b] += p*q`。

**为什么按相等的键配对就成立？** 设左右实际位移分别是 L、R，目标是 G。右表存的是 G−R，所以两个键相等恰好等价于 L+R=G。每个完整子集都能唯一拆成左右两部分，因此只会在一个匹配组里计数。

**复杂度：** 令 `M = 2^ceil(n/2)`。排序为 O(M log M)。对每个匹配组逐个处理左半记录，并遍历右半最多 21 个条数，合并共 O(nM)。总时间 O(nM)，空间 O(M)。

```cpp
#include <iostream>
#include <algorithm>
#include <array>
#include <utility>
#include <vector>
using namespace std;

using ll = long long;
using Point = pair<ll, ll>;

struct State {
    Point key;
    int count;
};

void enumerate(const vector<Point>& moves, int i, int end,
               ll x, ll y, int count, vector<State>& states) {
    if (i == end) {
        states.push_back({{x, y}, count});
        return;
    }
    enumerate(moves, i + 1, end, x, y, count, states);
    enumerate(moves, i + 1, end,
              x + moves[i].first, y + moves[i].second, count + 1, states);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll gx, gy;
    cin >> n >> gx >> gy;
    vector<Point> moves(n);
    for (auto& [x, y] : moves) cin >> x >> y;

    int mid = n / 2;
    vector<State> left, right;
    left.reserve(1 << mid);
    right.reserve(1 << (n - mid));
    enumerate(moves, 0, mid, 0, 0, 0, left);
    enumerate(moves, mid, n, 0, 0, 0, right);
    for (auto& [key, count] : right) {
        key = {gx - key.first, gy - key.second};
    }

    auto byKey = [](const State& a, const State& b) {
        return a.key < b.key;
    };
    sort(left.begin(), left.end(), byKey);
    sort(right.begin(), right.end(), byKey);

    vector<ll> ans(n + 1);
    int i = 0, j = 0;
    while (i < left.size() && j < right.size()) {
        if (left[i].key < right[j].key) {
            ++i;
        } else if (right[j].key < left[i].key) {
            ++j;
        } else {
            Point key = left[i].key;
            array<int, 21> rightFreq{};  //int rightFreq[21] = {};
            while (j < right.size() && right[j].key == key) {
                ++rightFreq[right[j].count];  //统计指令数
                ++j;
            }
            // 每条左半记录代表一种方案，逐条累加等价于乘左半频次。
            while (i < left.size() && left[i].key == key) {
                for (int b = 0; b <= n - mid; ++b) {
                    ans[left[i].count + b] += rightFreq[b];
                }
                ++i;
            }
        }
    }

    for (int k = 1; k <= n; ++k) cout << ans[k] << '\n';
}
```

```c++
//相向双指针
int i = 0, j = (int)R.size() - 1;
while(i < L.size() && j >= 0){
    long long x = L[i].x + R[j].x;
    long long y = L[i].y + R[j].y;
    if(x < gx || (x == gx && y < gy)){
        i++;
    }
    else if(x > gx || (x == gx && y > gy)){
        j--;
    }
    else{
        long long freq[21] = {};
        auto l = L[i], r = R[j];
        while(j >= 0 && R[j].x == r.x && R[j].y == r.y){
            freq[R[j].cnt]++;
            j--;
        }
        while(i < L.size() && L[i].x == l.x && L[i].y == l.y){
            for(int k = 0; k <= n-mid; k++){
                ans[L[i].cont+k] += freq[k];
            }
            i++;
        }
    }
}
```

