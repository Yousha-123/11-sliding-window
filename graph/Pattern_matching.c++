#include <iostream>
#include <vector>
#include <string>

using namespace std;

int hashfunc_1(const string& s, int q) {
    int h = 0;
    for (char c : s) {
        h = (h * 26 + (c - 'A')) % q;
    }
    return h;
}

pair<int, int> hashfunc_2(const string& p, int q) {
    int h = 0;
    int idx = -1;
    for (int i = 0; i < p.length(); ++i) {
        if (p[i] == '?') {
            idx = i;
            continue;
        }
        h = (h * 26 + (p[i] - 'A')) % q;
    }
    return make_pair(h, idx);
}

vector<int> modPatternMatchWildcard(int q, const string& p, const string& x) {
    vector<int> L;
    int m = p.length();
    int n = x.length();
    int d = 26;

    if (m > n) return L;

    int hash_x_virtual = hashfunc_1(x.substr(0, m), q);
    
    // Manual unpack instead of structured binding
    pair<int, int> res = hashfunc_2(p, q);
    int hash_p = res.first;
    int idx = res.second;

    int MSB_power = 1;
    for (int i = 0; i < m - 1; ++i) {
        MSB_power = (MSB_power * d) % q;
    }

    int WildcardBit_power = 1;
    for (int i = 0; i < m - idx - 1; ++i) {
        WildcardBit_power = (WildcardBit_power * d) % q;
    }

    for (int j = 0; j <= n - m; ++j) {
        int actual_hash = (hash_x_virtual - ((x[j + idx] - 'A') * WildcardBit_power) % q + q) % q;

        if (actual_hash == hash_p) {
            L.push_back(j);
        }

        if (j < n - m) {
            hash_x_virtual = ((hash_x_virtual - (x[j] - 'A') * MSB_power) * d + (x[j + m] - 'A')) % q;
            if (hash_x_virtual < 0) hash_x_virtual += q;
        }
    }

    return L;
}

int main() {
    string text = "ABACABADABACABA";
    string pattern = "ABA?ABA";
    int q = 101;

    vector<int> result = modPatternMatchWildcard(q, pattern, text);
    for (int i : result) {
        cout << "Pattern found at index: " << i << endl;
    }

    return 0;
}