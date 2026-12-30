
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
