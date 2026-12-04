## 📚单调栈：

> **栈内元素保持递增或递减顺序。新元素加入前，先弹出不符合要求的栈顶。**

最典型的问题是：对每个数，找到右边第一个比它大的数。

例如：

| 下标                   | 1    | 2    | 3    | 4    |
| ---------------------- | ---- | ---- | ---- | ---- |
| 数值                   | 2    | 1    | 4    | 3    |
| 右侧第一个更大数的下标 | 3    | 3    | 0    | 0    |

从左向右扫描，用**栈保存“还没找到答案的下标”**：

1. 遇到 `2`，入栈。
2. 遇到 `1`，不能解决 `2`，也入栈。
3. 遇到 `4`，它比栈顶的 `1` 大，确定 `1` 的答案并弹出；又比 `2` 大，确定 `2` 的答案并弹出；最后把 `4` 入栈。
4. 遇到 `3`，入栈。扫描结束，剩下的元素没有答案。

对应核心代码：

```c++
stack<int> st;
vector<int> answer(n + 1, 0);
// a 使用下标 1...n
for (int i = 1; i <= n; i++) {
    //出stack操作
    while (!st.empty() && a[st.top()] < a[i]) {
        answer[st.top()] = i;
        st.pop();
    }
    //入stack操作
    st.push(i);
}
//时间复杂度O(N)
```

单调栈在银组通常在“找最近的更大／更小元素”或“被遮挡、淘汰的候选”这类问题里使用。金组会把它与计数、状态维护等结合。

### 2022 January Silver：[Cow Frisbee](https://usaco.org/index.php?page=viewproblem2&cpid=1183&lang=zh)

两头牛能互传飞盘，当且仅当中间所有牛都比**两端中较矮的那头**矮。求所有合法配对的 `j - i + 1` 之和。原题身高互不相同。

![](images/17.png)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> h(n);
    for (int& height : h) {
        cin >> height;
    }
    vector<int> st;
    vector<int> answer(n, -1);  // 右边最近的更高牛，-1 表示不存在
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && h[st.back()] < h[i]) {
            int j = st.back();
            answer[j] = i;
            st.pop_back();
        }
        // 统计当前牛与左边最近的更高牛的距离
        if (!st.empty()) {
            total += i - st.back() + 1;
        }
        st.push_back(i);
    }
    // 统计每头牛与右边最近的更高牛的距离
    for (int i = 0; i < n; ++i) {
        if (answer[i] != -1) {
            total += answer[i] - i + 1;
        }
    }
    cout << total << '\n';
}
```

### 2021 January Silver：[No Time to Paint](https://usaco.org/index.php?cpid=1087&page=viewproblem2)

![](./images/18.png)

**栈里存什么**？ 存还可以向右延伸的笔画颜色，从栈底到栈顶由浅到深。扫到颜色 `c` 时，先弹掉比 `c` 深的颜色，因为这些笔画跨过当前位置会盖住它。弹完后，如果栈顶恰好是 `c`，就延长这笔。否则开始一笔 `c`。

可以对比 `BCB` 和 `BAB`。`BCB` 中，第一笔 `B` 可以跨过中间，再用更深的 `C` 覆盖，所以只需 **2 笔**。`BAB` 中，`A` 比 `B` 浅，两边的 `B` 要分别涂，共 3 笔。

###  1. 用单调栈算一段栅栏的最少笔数

从左到右扫描，栈里保存还能往右延伸的颜色，从栈底到栈顶由浅到深。

遇到当前颜色 `c`：

1. 弹出所有比 `c` 深的栈顶颜色。 这些深色不能跨过当前这一格，否则就得用浅色 `c` 覆盖深色。
2. 如果栈顶等于 `c`，这一格可以沿用之前的那一笔。 中间即使有最终要刷成深色的格子，也可以先让 `c` 刷过去，再用深色覆盖。
3. 如果栈空，或者栈顶比 `c` 浅，就新开一笔 `c`。 把 `c` 入栈，笔数加 `1`。

### 2. 正反各扫一遍，每次查询直接相加

- 从左往右扫，得到 `pre[i]`，表示刷完 `[1, i]` 的最少笔数。
- 从右往左扫，用同样的栈规则得到 `suf[i]`，表示刷完 `[i, N]` 的最少笔数。

```cpp
#include <bits/stdc++.h>
using namespace std;

// strokes[k] 是涂好前 k 段所需的最少笔数。
vector<int> buildPrefix(const string& s) {
    vector<int> strokes(s.size() + 1, 0);
    vector<char> active;

    for (int i = 0; i < (int)s.size(); ++i) {
        char color = s[i];
        while (!active.empty() && active.back() > color) {
            active.pop_back();
        }

        strokes[i + 1] = strokes[i];
        if (active.empty() || active.back() != color) {
            active.push_back(color);
            ++strokes[i + 1];
        }
    }
    return strokes;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> q >> s;

    vector<int> prefix = buildPrefix(s);
    reverse(s.begin(), s.end());
    vector<int> suffix = buildPrefix(s);

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << prefix[l - 1] + suffix[n - r] << '\n';
    }
}
//预处理 O(N)，每次询问 O(1)，额外空间 O(N)。
```

### 2021 December Gold：[HILO](https://usaco.org/index.php?page=viewproblem2&cpid=1162&lang=zh)

![](/Users/mingo/Desktop/Python-AmazingX/images/19.png)

**核心**：

1. HI 侧：保留 `x + 1` 在排列中出现之前的有效 HI。到了它的位置，它已经改成 LO，于是从这个位置之后，按之前保留下来的 HI 上界，重新判断哪些更大的数可以入栈。每次插入或删除，只检查它与前后邻居之间的 `HI → LO` 是否发生变化。总共 O(N) 次插删，每次 O(log N)，所以整题可以做到 O(Nlog N)。

   排列 **`5 2 4 3 1`** 看 x 从 `1` 变成 `2` 时，HI 栈怎么变化。下面的栈都按**栈底 → 栈顶**写。

   | \(x\) | 目标值 | 有效 HI 栈  | 为什么                                                       |
   | ----- | ------ | ----------- | ------------------------------------------------------------ |
   | `1`   | `1.5`  | `[5, 2]`    | `5` 和 `2` 依次回答 HI。后面的 `4`、`3` 都比 `2` 大，所以跳过。 |
   | `2`   | `2.5`  | `[5, 4, 3]` | `2` 改答 LO。轮到 `4` 时，HI 上界还是 `5`，所以 `4` 有效。接着 `3 < 4`，`3` 也有效。 |

   正扫时，`2` 离开 HI，`4` 和 `3` 恢复 。倒着看：`2` 加入 HI，直接弹出 `3` 和 `4`。因此HI 倒着预处理，当x=N->1时，每次处理v（v=x-1），弹出所有位置在 `v` 后面的栈顶元素，记到 `restore[v]`，再压入 `v`。这样正扫时，删掉 HI `v` 就知道该加回谁。

2. LO 侧：`x + 1` 成为目前最大的 LO。它出现之前的有效 LO 仍然有效，它出现之后的旧 LO 都会被它挡住。从 `x = 0` 更新到 `x = N`，每个数最多进入 LO 栈一次、弹出一次，所以 LO 侧的所有更新加起来是 \(O(N)\)。

   举例：例如排列 **`1 6 3 5 4 2`**，栈从底到顶写：

   | 栈   | \(x=2\)  | 发生的变化                            | \(x=3\)     |
   | ---- | -------- | ------------------------------------- | ----------- |
   | HI   | `[6, 3]` | 弹出 `3`，依次恢复 `5、4`             | `[6, 5, 4]` |
   | LO   | `[1, 2]` | `2` 排在 `3` 后面，弹出 `2`，压入 `3` | `[1, 3]`    |
   
   如果 x 从 `2` 变成 `3`，所以 `v = 3`。
   
   - **旧状态** `1(LO) → 6(HI) → 3(HI) → 2(LO)`。删掉旧配对 `3 → 2`，答案减 `1`。
   - **新状态** `1(LO) → 6(HI) → 3(LO) → 5(HI) → 4(HI)`。新增配对 `6 → 3`，答案加 `1`。
   
   这轮一减一加，答案仍然是 `1`，但贡献答案的配对换了。

```c++
// 旧 LO 栈顶在 p 右边，说明至少有一个旧 LO 能和 v 配对。
if (!lo.empty() && lo.back() > p) {
    --ans;
}

hi.pop_back();  // 弹掉旧的 v(HI)
while (!lo.empty() && lo.back() > p) {
    lo.pop_back();
}

// 两个栈顶中，下标更大的就是 v 前面最近的有效回答。
if (!hi.empty() && (lo.empty() || hi.back() > lo.back())) {
    ++ans;
}

lo.push_back(p);
// 最后再恢复 p 右边的 HI。
```

```c++
//1.有效 HI 递减，有效 LO 递增。 两个栈都按原排列中的位置从左到右存有效猜测。
//2.HI 倒着预处理。 从 x=N 开始，让 v = N, N-1, ..., 1 依次变成 HI。`v` 比已有的 HI 都小，所以弹出所有位置在 v 后面的栈顶元素，记到 restore[v]，再压入 v。这样正扫时，删掉 HI v 就知道该加回谁。
//3.LO 正着更新。 当 x 从 v - 1 变成 v，删掉 HI v，恢复 restore[v] 中的 HI。然后弹出所有位置在 v 后面的旧 LO，把 v 加入 LO 栈。
//4.用 set 按原下标维护有效回答。 每次插入或删除，只更新前后邻居之间的 HI → LO 数量。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> pos(n + 1);
    for (int i = 1; i <= n; ++i) {
        int value;
        cin >> value;
        pos[value] = i;
    }

    // restore[v] 记录正扫时，v 离开 HI 后需要恢复的 HI 位置。
    vector<vector<int>> restore(n + 1);
    vector<int> hi;
    for (int v = n; v >= 1; --v) {
        int p = pos[v];
        while (!hi.empty() && hi.back() > p) {
            restore[v].push_back(hi.back());
            hi.pop_back();
        }
        hi.push_back(p);
    }

    // 倒扫结束后，hi 对应 x = 0，此时有效回答全是 HI。
    set<int> active(hi.begin(), hi.end());//实际每一轮 HI 或 LO 回答的猜测下标
    vector<char> isHi(n + 1, true);//记录原排列中每个位置是 HI 还是 LO
    vector<int> lo;
    int total = 0;

    // 位置 0 表示缺少邻居。
    auto countPair = [&](int left, int right) {
        return left != 0 && right != 0 && isHi[left] && !isHi[right];
    };

    auto add = [&](int p) {
        auto it = active.lower_bound(p);  //插入后的右邻居
        int left = (it == active.begin() ? 0 : *prev(it));
        int right = (it == active.end() ? 0 : *it);

        // left → right 被拆成 left → p 和 p → right。
        total -= countPair(left, right);
        total += countPair(left, p) + countPair(p, right);
        active.insert(it, p);
    };

    auto remove = [&](int p) {
        auto it = active.find(p);
        auto nextIt = next(it);
        int left = (it == active.begin() ? 0 : *prev(it));
        int right = (nextIt == active.end() ? 0 : *nextIt);

        // 删掉 p 后，left 和 right 成为邻居。
        total -= countPair(left, p) + countPair(p, right);
        total += countPair(left, right);
        active.erase(it);
    };

    cout << total << '\n';  // x = 0

    for (int v = 1; v <= n; ++v) {
        int p = pos[v];

        // 先按 HI 删除 v，再恢复被它挡住的 HI。
        remove(p);
        for (int restoredPos : restore[v]) {
            add(restoredPos);
        }

        // v 成为最大的 LO，挡住它后面的旧 LO。
        while (!lo.empty() && lo.back() > p) {
            remove(lo.back());
            lo.pop_back();
        }

        isHi[p] = false;
        lo.push_back(p);
        add(p);

        cout << total << '\n';  // x = v
    }
}
```