#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; 
    if (!(cin >> t)) return 0;
    while (t--) {
        int n; 
        cin >> n;
        vector<long long> b(n);
        for (int i = 0; i < n; ++i) cin >> b[i];

        bool ok = true;
        long long pref = b[0];
        for (int i = 1; i < n && ok; ++i) {
            long long bound = 2 * pref - 1;
            if (b[i] > bound) ok = false;
            pref = min(pref, b[i]);
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
