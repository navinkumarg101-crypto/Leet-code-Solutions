# BNCROBOT

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

### Bouncing Robot

A robot moves along a corridor of $W + 1$ cells, numbered $0, 1, \ldots, W$ from left to right. It executes a program $S$: a string of $N$ commands, each of which is `L` or `R`.

- On `L`, the robot moves one cell to the left. If it is in cell $0$, it bounces off the wall and moves to cell $1$ instead.
- On `R`, the robot moves one cell to the right. If it is in cell $W$, it bounces off the wall and moves to cell $W - 1$ instead.

Nobody remembers in which cell the robot started. Answer $Q$ questions. In the $i$-th question, the robot was seen in cell $Y_i$ right after executing the first $K_i$ commands of $S$; count the cells $x$ ($0 \leq x \leq W$) such that a robot starting in cell $x$ is in cell $Y_i$ after executing the first $K_i$ commands.

### Input Format
- The first line of input will contain a single integer $T$, denoting the number of test cases.
- Each test case consists of multiple lines of input.
- The first line of each test case contains three space-separated integers $N$, $W$ and $Q$ — the length of the program, the number of the rightmost cell and the number of questions.
- The second line contains the program $S$, a string of $N$ characters, each `L` or `R`.
- The $i$-th of the next $Q$ lines contains two space-separated integers $K_i$ and $Y_i$ — the $i$-th question.
### Output Format

For each question, output on a new line a single integer — the number of cells $x$ ($0 \leq x \leq W$) such that a robot starting in cell $x$ is in cell $Y_i$ after executing the first $K_i$ commands of $S$.

### Constraints
- $1 \leq T \leq 10^4$
- $1 \leq N \leq 2 \cdot 10^5$
- $1 \leq W \leq 10^9$
- $1 \leq Q \leq 2 \cdot 10^5$
- $S$ consists only of the characters `L` and `R`.
- $0 \leq K_i \leq N$
- $0 \leq Y_i \leq W$
- The sum of $N$ over all test cases does not exceed $2 \cdot 10^5$.
- The sum of $Q$ over all test cases does not exceed $2 \cdot 10^5$.
### Sample 1:
Input
Output
```
2
8 6 7
LLRRRRRR
0 3
2 0
6 5
6 6
4 4
7 4
8 6
2 1000000000 3
LR
2 2
2 1
1 1000000000

```
```
1
2
3
2
1
0
4
2
1
0

```
### Explanation:

 **Test case 1:** The program is `LLRRRRRR` and the corridor has cells $0$ to $6$.

- After $0$ commands, only a robot that started in cell $3$ is in cell $3$.
- After `LL`, a robot is in cell $0$ if it started in cell $0$ or $2$: for example, $2 \to 1 \to 0$ and $0 \to 1 \to 0$.
- After `LLRRRR`, a robot is in cell $5$ if it started in cell $1$, $3$ or $5$, and in cell $6$ if it started in cell $4$ or $6$.
- After `LLRR`, a robot is in cell $4$ only if it started in cell $4$.
- After `LLRRRRR`, no robot is in cell $4$.
- After all $8$ commands, a robot is in cell $6$ if it started in cell $0$, $2$, $4$ or $6$. For example, $0 \to 1 \to 0 \to 1 \to 2 \to 3 \to 4 \to 5 \to 6$.

 **Test case 2:** After `LR`, a robot is in cell $2$ if it started in cell $0$ or $2$, and in cell $1$ if it started in cell $1$. After `L`, no robot is in cell $10^9$.

## Solution

**Language:** C++  
**Runtime:** 0.07 s  
**Memory:** N/A  
**Submitted:** 2026-12-30T15:43:07.260Z  

```cpp

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Query {
    int k;
    ll y;
    int id;
};

void solve() {
    int N, Q;
    ll W;
    cin >> N >> W >> Q;

    string S;
    cin >> S;

    ll M = W + 1;
    ll offset = 0;

    // Initially, every cell contains exactly one robot.
    // Store only cells whose count has changed.
    unordered_map<ll, ll> cnt;
    cnt.reserve(4 * N + 10);
    cnt.max_load_factor(0.7);

    auto get = [&](ll pos) -> ll {
        ll idx = (pos + offset) % M;

        auto it = cnt.find(idx);
        if (it == cnt.end()) return 1;

        return it->second;
    };

    auto setValue = [&](ll pos, ll value) {
        ll idx = (pos + offset) % M;
        cnt[idx] = value;
    };

    vector<Query> queries(Q);

    for (int i = 0; i < Q; i++) {
        cin >> queries[i].k >> queries[i].y;
        queries[i].id = i;
    }

    sort(queries.begin(), queries.end(),
         [](const Query& a, const Query& b) {
             return a.k < b.k;
         });

    vector<ll> ans(Q);

    int processed = 0;

    for (const auto& qu : queries) {

        while (processed < qu.k) {

            if (S[processed] == 'L') {

                ll extra = get(0);

                offset = (offset + 1) % M;

                setValue(W, 0);

                ll current = get(1);
                setValue(1, current + extra);

            } else {

                ll extra = get(W);

                offset = (offset + M - 1) % M;

                setValue(0, 0);

                ll current = get(W - 1);
                setValue(W - 1, current + extra);
            }

            processed++;
        }

        ans[qu.id] = get(qu.y);
    }

    for (ll x : ans) {
        cout << x << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        solve();
    }

    return 0;
}

```

---

[View on CodeChef](https://www.codechef.com/problems/BNCROBOT)