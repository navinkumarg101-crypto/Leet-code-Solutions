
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
