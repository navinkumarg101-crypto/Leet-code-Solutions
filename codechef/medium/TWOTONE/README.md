# TWOTONE

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

### Two-Tone Tree

You are given a tree with $N$ vertices, numbered from $1$ to $N$. A *leaf* is a vertex with exactly one incident edge.

Color every edge either red or blue such that the simple path between any two distinct leaves contains at least one edge of each color.

Determine whether this is possible and, if so, output any valid coloring.

### Input Format
- The first line of input will contain a single integer $T$, denoting the number of test cases.
- Each test case consists of multiple lines of input.
- The first line of each test case contains a single integer $N$ — the number of vertices of the tree.
- Each of the next $N - 1$ lines contains two space-separated integers $U$ and $V$ — the endpoints of an edge. It is guaranteed that the edges form a tree.
### Output Format

For each test case, if there is no valid coloring, output on a new line `NO`.

Otherwise, output `YES` on a new line, followed by a string of $N - 1$ characters on the next line, where the $i$-th character is `R` if the $i$-th edge of the input is red, and `B` if it is blue. If there are multiple valid colorings, you may print any of them.

Each letter of `YES` and `NO` may be printed in either uppercase or lowercase. The coloring string must use uppercase `R` and `B`.

### Constraints
- $1 \leq T \leq 10^4$
- $3 \leq N \leq 2 \cdot 10^5$
- $1 \leq U, V \leq N$
- The given edges form a tree.
- The sum of $N$ over all test cases does not exceed $2 \cdot 10^5$.
### Sample 1:
Input
Output
```
3
8
3 1
5 2
3 5
6 4
7 5
3 6
4 8
10
7 2
1 2
4 3
7 4
2 10
9 5
8 4
9 7
6 9
5
4 2
2 5
2 1
1 3

```
```
YES
RRBBBRB
NO
YES
BRBR

```
### Explanation:

 **Test case 1:** The leaves are vertices $1, 2, 7, 8$. For example, the path between leaves $1$ and $8$ goes through vertices $1, 3, 6, 4, 8$, and its edges are red, red, blue, blue.

 **Test case 2:** It can be shown that no valid coloring exists.

 **Test case 3:** The leaves are vertices $3, 4, 5$. The path between leaves $4$ and $5$ has one blue edge and one red edge.

## Solution

**Language:** C++  
**Runtime:** 0.28 s  
**Memory:** N/A  
**Submitted:** 2026-12-30T15:56:04.064Z  

```cpp
#include <bits/stdc++.h>
using namespace std;

struct Choice {
    int prev = -1;
    int childState = -1;
    int color = -1;
};

void solve() {
    int n;
    cin >> n;

    vector<vector<pair<int, int>>> adj(n + 1);
    vector<int> deg(n + 1, 0);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back({v, i});
        adj[v].push_back({u, i});

        deg[u]++;
        deg[v]++;
    }

    // Root the tree
    vector<int> parent(n + 1, 0);
    vector<int> parentEdge(n + 1, -1);
    vector<int> order;

    order.push_back(1);
    parent[1] = -1;

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        for (auto [v, id] : adj[u]) {
            if (v == parent[u]) continue;

            parent[v] = u;
            parentEdge[v] = id;
            order.push_back(v);
        }
    }

    // DP states:
    // bit 0 = number of leaves in red component of u
    // bit 1 = number of leaves in blue component of u
    // Each count must be at most 1.
    vector<int> dp(n + 1, 0);

    // Bottom-up DP
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];

        int cur = 0;

        // A leaf belongs to both components containing itself.
        if (deg[u] == 1)
            cur = (1 << 3);
        else
            cur = (1 << 0);

        for (auto [v, id] : adj[u]) {
            if (v == parent[u]) continue;

            int nxt = 0;

            for (int s = 0; s < 4; s++) {
                if (!(cur & (1 << s))) continue;

                int r = (s >> 1);
                int b = (s & 1);

                for (int t = 0; t < 4; t++) {
                    if (!(dp[v] & (1 << t))) continue;

                    int cr = (t >> 1);
                    int cb = (t & 1);

                    // Connect child using RED edge
                    if (r + cr <= 1) {
                        int ns = ((r + cr) << 1) | b;
                        nxt |= (1 << ns);
                    }

                    // Connect child using BLUE edge
                    if (b + cb <= 1) {
                        int ns = (r << 1) | (b + cb);
                        nxt |= (1 << ns);
                    }
                }
            }

            cur = nxt;
        }

        dp[u] = cur;
    }

    // No valid state at root
    if (dp[1] == 0) {
        cout << "NO\n";
        return;
    }

    string ans(n - 1, 'R');

    // Reconstruct the coloring
    function<void(int, int)> reconstruct =
        [&](int u, int target) {

        vector<int> children;
        vector<int> edges;

        for (auto [v, id] : adj[u]) {
            if (v == parent[u]) continue;

            children.push_back(v);
            edges.push_back(id);
        }

        int m = (int)children.size();

        vector<array<Choice, 4>> back(m + 1);

        int cur = 0;

        if (deg[u] == 1)
            cur = (1 << 3);
        else
            cur = (1 << 0);

        for (int i = 0; i < m; i++) {
            int v = children[i];

            int nxt = 0;

            for (int s = 0; s < 4; s++) {
                if (!(cur & (1 << s))) continue;

                int r = s >> 1;
                int b = s & 1;

                for (int t = 0; t < 4; t++) {
                    if (!(dp[v] & (1 << t))) continue;

                    int cr = t >> 1;
                    int cb = t & 1;

                    // RED edge
                    if (r + cr <= 1) {
                        int ns = ((r + cr) << 1) | b;

                        if (!(nxt & (1 << ns))) {
                            nxt |= (1 << ns);
                            back[i + 1][ns] = {s, t, 0};
                        }
                    }

                    // BLUE edge
                    if (b + cb <= 1) {
                        int ns = (r << 1) | (b + cb);

                        if (!(nxt & (1 << ns))) {
                            nxt |= (1 << ns);
                            back[i + 1][ns] = {s, t, 1};
                        }
                    }
                }
            }

            cur = nxt;
        }

        vector<int> childTargets(m);

        int state = target;

        for (int i = m; i >= 1; i--) {
            Choice c = back[i][state];

            ans[edges[i - 1]] = (c.color == 0 ? 'R' : 'B');

            childTargets[i - 1] = c.childState;
            state = c.prev;
        }

        for (int i = 0; i < m; i++) {
            reconstruct(children[i], childTargets[i]);
        }
    };

    int rootState = 0;

    for (int s = 0; s < 4; s++) {
        if (dp[1] & (1 << s)) {
            rootState = s;
            break;
        }
    }

    reconstruct(1, rootState);

    cout << "YES\n";
    cout << ans << '\n';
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

[View on CodeChef](https://www.codechef.com/problems/TWOTONE)