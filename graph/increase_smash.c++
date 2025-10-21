#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        set<int> s;
        for (int x : a)
            if (x > 0)
                s.insert(x);

        int k = s.size();
        cout << (2 * k - 1) << "\n";
    }
    return 0;
}