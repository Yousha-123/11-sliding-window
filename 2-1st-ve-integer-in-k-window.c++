#include <iostream>
#include <vector>
#include <deque>

using namespace std;

vector<int> printfirstnegative(vector<int>& v, int k) {
    vector<int> result;
    int i = 0, j = 0;
    deque<int> dq;

    while (j < v.size()) {
        if (v[j] < 0) {
            result.push_back(v[j]);
        }

        if (j - i + 1 == k) {
            if (!dq.empty()) {
                result.push_back(dq.front());
            } else {
                result.push_back(0);
            }

            if (v[i] < 0 && !dq.empty()) {
                dq.pop_front();
            }

            i++;
        }
        j++;
    }
    return result;
}

int main() {
    int n;
    cin >> n;
    vector<int> v(n);

    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    int k;
    cin >> k;

    vector<int> res = printfirstnegative(v, k);
    for (int i = 0; i < res.size(); i++) {
        cout << res[i] << " ";
    }
    return 0;
}