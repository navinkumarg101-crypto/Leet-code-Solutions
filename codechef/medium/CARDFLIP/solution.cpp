
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N;
    cin >> N;

    long long ans = 0;

    vector<long long> inc, dec;

    for (int i = 0; i < N; i++) {
        long long A, B;
        cin >> A >> B;

        ans += min(A, B);

        if (A > B) {
            inc.push_back(A - B);
        } else {
            dec.push_back(B - A);
        }
    }

    sort(inc.rbegin(), inc.rend());
    sort(dec.rbegin(), dec.rend());

    int takeInc = min((int)inc.size(), (int)dec.size() + 1);
    int takeDec = min((int)dec.size(), (int)inc.size());

    for (int i = 0; i < takeInc; i++) {
        ans += inc[i];
    }

    for (int i = 0; i < takeDec; i++) {
        ans += dec[i];
    }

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
