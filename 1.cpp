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
    size_t i = 0, j = 0;
    while (i < left.size() && j < right.size()) {
        if (left[i].key < right[j].key) {
            ++i;
        } else if (right[j].key < left[i].key) {
            ++j;
        } else {
            Point key = left[i].key;
            array<int, 21> rightFreq{};  //int rightFreq[21] = {};
            while (j < right.size() && right[j].key == key) {
                ++rightFreq[right[j].count];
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