#include <bits/stdc++.h>
using namespace std;

static inline bool would_make_three(const vector<int>& q, int x) {
    if ((int)q.size() < 2) return false;
    int a = q[(int)q.size() - 2];
    int b = q[(int)q.size() - 1];
    if (a < b && b < x) return true;
    if (a > b && b > x) return true;
    return false;
}
static inline bool second_choice_feasible(const vector<int>& q,
                                          const deque<int>& d,
                                          bool takeLeft) {
    int second = takeLeft ? d.front() : d.back();
    int l = 0, r = (int)d.size() - 1;
    if (takeLeft) ++l; else --r;
    if (l > r) return true;
    int first = q.back();
    auto ok_with = [&](int third) -> bool {
        if (first < second && second < third) return false;
        if (first > second && second > third) return false;
        return true;
    };
    if (ok_with(d[l])) return true;
    if (ok_with(d[r])) return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; 
    if (!(cin >> T)) return 0;
    while (T--) {
        int n; cin >> n;
        deque<int> d(n);
        for (int i = 0; i < n; ++i) cin >> d[i];

        vector<int> q; q.reserve(n);
        string ans; ans.reserve(n);

        while (!d.empty()) {
            if (q.size() == 0) {
                if (d.front() <= d.back()) {
                    q.push_back(d.front()); d.pop_front(); ans.push_back('L');
                } else {
                    q.push_back(d.back());  d.pop_back();  ans.push_back('R');
                }
            } else if (q.size() == 1) {
                bool canL = second_choice_feasible(q, d, true);
                bool canR = second_choice_feasible(q, d, false);
                if (canL && (!canR || d.front() <= d.back())) {
                    q.push_back(d.front()); d.pop_front(); ans.push_back('L');
                } else if (canR) {
                    q.push_back(d.back());  d.pop_back();  ans.push_back('R');
                } else {
                    if (d.front() <= d.back()) {
                        q.push_back(d.front()); d.pop_front(); ans.push_back('L');
                    } else {
                        q.push_back(d.back());  d.pop_back();  ans.push_back('R');
                    }
                }
            } else {
                int L = d.front(), R = d.back();
                bool badL = would_make_three(q, L);
                bool badR = would_make_three(q, R);

                if (!badL && (badR || L <= R)) {
                    q.push_back(L); d.pop_front(); ans.push_back('L');
                } else if (!badR) {
                    q.push_back(R); d.pop_back(); ans.push_back('R');
                } else {
                    if (L <= R) { q.push_back(L); d.pop_front(); ans.push_back('L'); }
                    else        { q.push_back(R); d.pop_back();  ans.push_back('R'); }
                }
            }
        }

        cout << ans << '\n';
    }
    return 0;
}
