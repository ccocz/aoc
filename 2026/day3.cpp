#include <bits/stdc++.h>

using namespace std;

int main() {
    vector<string> v;

    string s;

    while (getline(cin, s)) {
        v.push_back(s);
    }

    int ans = 0;

    for (int i = 0; i < v.size(); ++i) {
        for (int j = 0; j < v[0].size(); ++j) {
            for (int k = j + 1; k < v[0].size(); ++k) {
                for (int m = 0; m < v[0].size(); ++m) {
                    ans += v[i][j] == '#'
                    && i + m < v.size()
                    && v[i + m][k] == '#'
                    && i + (k - j) < v.size()
                    && j - m >= 0
                    && v[i + (k - j)][j - m] == '#'
                    && (i + (k - j)) + m < v.size()
                    && v[i + (k - j) + m][k - m] == '#';
                }
            }
        }
    }

    cout << ans << endl;

    return 0;
}
