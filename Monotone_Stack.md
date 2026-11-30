## 📚单调栈：

> **栈内元素保持递增或递减顺序。新元素加入前，先弹出不符合要求的栈顶。**

最典型的问题是：对每个数，找到右边第一个比它大的数。

例如：

| 下标                   | 1    | 2    | 3    | 4    |
| ---------------------- | ---- | ---- | ---- | ---- |
| 数值                   | 2    | 1    | 4    | 3    |
| 右侧第一个更大数的下标 | 3    | 3    | 0    | 0    |

从左向右扫描，用栈保存“还没找到答案的下标”：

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
```

单调栈值得在 **USACO 银组阶段掌握**，金组会把它与计数、状态维护等结合。它没有固定在哪场比赛出现，通常在“找最近的更大／更小元素”或“被遮挡、淘汰的候选”这类问题里使用。

## 单调栈需要关注什么

1. **栈里存什么？** 如果答案需要位置或距离，通常存下标，再用 `a[st.back()]` 比较大小。
2. **什么情况下弹栈？** 先用题意解释为什么这个候选已经失效，再确定比较符号。比如从右往左找右侧第一个**严格更大**的元素，就弹掉所有 `<= a[i]` 的栈顶。
3. **为什么是 \(O(N)\)？** 每个元素最多入栈一次、出栈一次，所有 `while` 加起来最多弹 \(N\) 次。

可以用 `[2, 2, 3]` 追问一句：「第一个 `2` 右边第一个严格更大的是谁？」能解释为什么第二个 `2` 要弹掉，就能从题意推导 `<=`。

### 2022 January Silver：Cow Frisbee

两头牛能互传飞盘，当且仅当中间所有牛都比**两端中较矮的那头**矮。求所有合法配对的 `j - i + 1` 之和。原题身高互不相同。[usaco.org](https://usaco.org/index.php/index.php?cpid=1183&page=viewproblem2&utm_source=chatgpt.com)

**怎么想到单调栈？** 先固定较矮的牛。假如它右边最近的更高牛在位置 `j`，两者中间的牛一定都比它矮，所以这对合法。再往右找更高的牛时，`j` 就会挡在中间。左边同理。于是每头牛只需要找左右最近的更高牛，每个合法配对恰好由较矮的那头统计一次。[usaco.org](https://usaco.org/current/data/sol_prob2_silver_jan22.html?utm_source=chatgpt.com)

手算 `[4, 1, 3]` 时，可以先让学生列出合法配对，再问每一对应该由哪头牛统计。三对的距离分别是 `2、3、2`，总和是 `7`。

```cpp
#include <bits/stdc++.h>
using namespace std;

// 统计每头牛和它左边最近的更高牛之间的距离。
long long sumToLeft(const vector<int>& h) {
    vector<int> st;
    long long total = 0;

    for (int i = 0; i < (int)h.size(); ++i) {
        while (!st.empty() && h[st.back()] < h[i]) {
            st.pop_back();
        }
        if (!st.empty()) {
            total += i - st.back() + 1;
        }
        st.push_back(i);
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> h(n);
    for (int& height : h) cin >> height;

    long long answer = sumToLeft(h);
    reverse(h.begin(), h.end());
    answer += sumToLeft(h);
    cout << answer << '\n';
}
```

时间和空间都是 \(O(N)\)。原题的身高已经是 `1…N` 的排列。如果想接上**离散化**，可以另加一道课堂改编：身高改成任意互不相同的整数，每次询问较矮端身高在 `[L, R]` 内的配对距离总和。单调栈先按**位置**算贡献，再按**身高排名**存贡献并做前缀和。[usaco.org](https://usaco.org/index.php/index.php?cpid=1183&page=viewproblem2&utm_source=chatgpt.com)

### 2021 January Silver：No Time to Paint

每次询问让区间 `[l, r]` 保持空白，求涂好其余栅栏的最少笔数。一笔不能跨过空白区间，所以可以预处理所有前缀、后缀的笔数，每次查询把两段的答案相加。[usaco.org](https://usaco.org/index.php?cpid=1087&page=viewproblem2&utm_source=chatgpt.com)

**栈里存什么？** 存还可以向右延伸的笔画颜色，从栈底到栈顶由浅到深。扫到颜色 `c` 时，先弹掉比 `c` 深的颜色，因为这些笔画跨过当前位置会盖住它。弹完后，如果栈顶恰好是 `c`，就延长这笔。否则开始一笔 `c`。[usaco.org](https://usaco.org/current/data/sol_prob2_silver_jan21.html?utm_source=chatgpt.com)

上课可以让学生对比 `BCB` 和 `BAB`。`BCB` 中，第一笔 `B` 可以跨过中间，再用更深的 `C` 覆盖，所以只需 **2 笔**。`BAB` 中，`A` 比 `B` 浅，两边的 `B` 要分别涂，共 **3 笔**。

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