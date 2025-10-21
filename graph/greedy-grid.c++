#include <iostream>
#include <vector>
#include <set>
using namespace std;

bool can_be_good(vector<int>& a) {
    set<int> vals;
    for (int x : a) {
        if (x != -1) vals.insert(x);
    }
    if (vals.empty()) return true;
    if (vals.size() > 1) return false;
    int k = *vals.begin();
    return k > 0;
}

int main() { 

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }

        cout << (can_be_good(a) ? "YES" : "NO") << '\n';
    }

    return 0;
}