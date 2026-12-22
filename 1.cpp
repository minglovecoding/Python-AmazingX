<<<<<<< HEAD
#include <bits/stdc++.h>
using namespace std;

double p[1005][1005];

int main() {
    int T, K;
    cin >> T >> K;
    p[1][1] = 1;
    for (int i = 2; i <= T; i++) {
        for (int j = 1; j <= i; j++) {
            p[i][j] = (p[i-1][j-1] + p[i-1][j]) / 2;
        }
    }
    double dp = 0;
    for (int k = 1; k <= K; k++) {
        double next = 0;
        for (int j = 1; j <= T; j++) {
            next += p[T][j] * max(double(j), dp);
        }
        dp = next;
    }
    cout << fixed << setprecision(10) << dp << '\n';
}
=======
#include <iostream>
#include <cstdlib>
#include <map>
using namespace std;

int main() {
    map<string, int> cnt;
cnt["Bessie"]++;
cnt["Elsie"]++;
cnt["Bessie"]++;

//cout << cnt["Bessie"]; // 2
for (auto& [name, times] : cnt) {
    cout << name << ' ' << times << '\n';
}
}
//g++ -std=c++17 1.cpp
>>>>>>> 53e4eae (update)
