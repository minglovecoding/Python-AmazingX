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

| 真题                           | 组别 | 单调栈的用途                                   |
| ------------------------------ | ---- | ---------------------------------------------- |
| 2021 January：No Time to Paint | 银组 | 维护仍能继续使用的颜色，计算前缀、后缀涂色次数 |
| 2022 January：Cow Frisbee      | 银组 | 找左右最近的更高奶牛，统计可以传飞盘的组合     |
| 2021 December：HILO            | 金组 | 维护有效候选，更新不同猜测值下的答案           |