#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; 
    if (!(cin >> T)) return 0;
    while (T--) {
        int n; ll c;
        cin >> n >> c;
        multiset<ll> s;
        for (int i = 0; i < n; ++i) {
            ll x; cin >> x;
            s.insert(x);
        }

        ll coins = 0;
        for (int i = 0; i < n; ++i) {
            ll threshold = c / (1LL << i);
            auto it = s.upper_bound(threshold);
            if (it != s.begin()) {
                --it;
                s.erase(it);
            } else {
                auto it2 = prev(s.end());
                s.erase(it2);
                ++coins;
            }
        }
        cout << coins << "\n";
    }
    return 0;
}
