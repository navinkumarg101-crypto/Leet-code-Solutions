#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int N;
        cin >> N;

        vector<int> A(N + 1);
        vector<int> cnt(N + 1, 0);

        for (int i = 1; i <= N; i++) {
            cin >> A[i];
            cnt[A[i]]++;
        }

        int max1 = 0, c1 = 0;
        for (int i = 1; i <= N; i++) {
            if (cnt[i] > max1) {
                max1 = cnt[i];
                c1 = 1;
            } else if (cnt[i] == max1) {
                c1++;
            }
        }

        int ans = 0;
        if (c1 == 1) {
            ans = 1;
        } else if (c1 == 2) {
            for (int i = 1; i <= N; i++) {
                if (cnt[i] == max1 && cnt[A[i]] == max1) {
                    ans++;
                }
            }
        } else {
            ans = 0;
        }

        cout << ans << '\n';
    }

    return 0;
}