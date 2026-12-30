# EXTRSUMS

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

### Extreme Sums

You are given an array $A_1, A_2, \ldots, A_N$.

Find any permutation $P_1, P_2, \ldots, P_N$ of $1, 2, \ldots, N$ such that for every $i$ ($1 \leq i \leq N$),

$$
A_i = P_i + \max_{1 \leq j \leq i} P_j + \min_{i \leq j \leq N} P_j,
$$

or report that no such permutation exists.

Here, $P_1, P_2, \ldots, P_N$ is a permutation of the integers from $1$ to $N$ if $1 \leq P_i \leq N$ for all $1 \leq i \leq N$, and all $P_i$ are distinct.

### Input Format
- The first line of input will contain a single integer $T$, denoting the number of test cases.
- Each test case consists of two lines of input.
- The first line of each test case contains a single integer $N$ — the length of the array.
- The second line contains $N$ space-separated integers $A_1, A_2, \ldots, A_N$ — the elements of the array.
### Output Format

For each test case, output `-1` on a new line if no such permutation exists. Otherwise, output on a new line $N$ space-separated integers $P_1, P_2, \ldots, P_N$ — a suitable permutation.

If there are multiple valid permutations, you may print any of them.

### Constraints
- $1 \leq T \leq 10^5$
- $1 \leq N \leq 3 \cdot 10^5$
- $1 \leq A_i \leq 3 \cdot N$
- The sum of $N$ over all test cases does not exceed $3 \cdot 10^5$.
### Sample 1:
Input
Output
```
3
5
5 4 11 13 11
3
3 6 9
4
5 7 6 10

```
```
2 1 4 5 3
1 2 3
-1

```
### Explanation:

 **Test case 1:** For $P = [2, 1, 4, 5, 3]$, the prefix maxima are $[2, 2, 4, 5, 5]$ and the suffix minima are $[1, 1, 3, 3, 3]$, so the sums are $[5, 4, 11, 13, 11]$.

 **Test case 2:** The permutation $P = [1, 2, 3]$ works.

 **Test case 3:** It can be shown that no valid permutation exists.

## Solution

**Language:** C++  
**Runtime:** 0.04 s  
**Memory:** N/A  
**Submitted:** 2026-12-30T15:10:40.848Z  

```cpp

#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N;
    cin >> N;

    vector<long long> A(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }

    vector<int> P(N);
    vector<bool> used(N + 1, false);

    int mx = 0;
    int mn = 1;
    bool ok = true;

    for (int i = 0; i < N; i++) {

        // Find the smallest unused number
        while (mn <= N && used[mn]) {
            mn++;
        }

        if (mn > N) {
            ok = false;
            break;
        }

        int p;

        if (A[i] > 2LL * mx + mn) {

            // Current element is a new prefix maximum
            long long val = A[i] - mn;

            if (val % 2 != 0) {
                ok = false;
                break;
            }

            val /= 2;

            if (val <= mx || val > N) {
                ok = false;
                break;
            }

            p = (int)val;

        } else {

            // Current element is not a new prefix maximum
            long long val = A[i] - mx - mn;

            if (val < mn || val > mx || val > N) {
                ok = false;
                break;
            }

            p = (int)val;
        }

        // Check whether p is already used
        if (p < 1 || p > N || used[p]) {
            ok = false;
            break;
        }

        P[i] = p;
        used[p] = true;

        mx = max(mx, p);
    }

    if (!ok) {
        cout << -1 << '\n';
        return;
    }

    // Final verification
    int prefMax = 0;
    vector<int> suffMin(N);

    suffMin[N - 1] = P[N - 1];

    for (int i = N - 2; i >= 0; i--) {
        suffMin[i] = min(suffMin[i + 1], P[i]);
    }

    for (int i = 0; i < N; i++) {
        prefMax = max(prefMax, P[i]);

        if (1LL * P[i] + prefMax + suffMin[i] != A[i]) {
            cout << -1 << '\n';
            return;
        }
    }

    for (int i = 0; i < N; i++) {
        cout << P[i] << (i == N - 1 ? '\n' : ' ');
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

[View on CodeChef](https://www.codechef.com/problems/EXTRSUMS)