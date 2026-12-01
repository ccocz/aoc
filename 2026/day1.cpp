#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    map<int, int> m;

    while (cin >> n) {
        m[n]++;
    }

    vector<pair<int, int>> v;

    for (auto& sal : m) {
        v.push_back(make_pair(sal.second, sal.first));
    }

    sort(v.begin(), v.end());
    int mm = v.size() - 1;

    cout << 1LL * v[mm].second * v[mm - 1].second * v[mm - 2].second << endl;
    cout << 1LL * v[0].second * v[1].second * v[2].second << endl;

    return 0;
}
