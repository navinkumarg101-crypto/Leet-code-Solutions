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