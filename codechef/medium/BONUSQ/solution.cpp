#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int N, M, K;
        cin >> N >> M >> K;

        vector<string> S(N);
        vector<int> base(N, 0);

        for (int i = 0; i < N; i++) {
            cin >> S[i];
            for (char c : S[i]) {
                if (c == '1') base[i]++;
            }
        }

        int ans = 0;
        for (int j = 0; j < M; j++) {
            int passed = 0;
            for (int i = 0; i < N; i++) {
                int score = base[i] + (S[i][j] == '0' ? 1 : 0);
                if (score >= K) passed++;
            }
            ans = max(ans, passed);
        }

        cout << ans << '\n';
    }

    return 0;
}