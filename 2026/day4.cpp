#include <bits/stdc++.h>

using namespace std;

int main() {
    vector<string> v;

    string s, mal = "";
    while (cin >> s) {
        mal += s;
    }
    v.push_back(mal);

    int sala = 0;

    for (const string& z : v) {
        for (int i = 1; i <= z.size(); ++i) {
            bool ok = true;
            vector<set<char>> mal(i);

            for (int j = 0; j < z.size() && ok; ++j) {
                if (z[j] != '?') mal[j % i].insert(z[j]);
            }

            for (auto& mala: mal) {
                ok &= mala.size() <= 1;
            }

            if (ok) {
                sala += i;
                break;
            }
        }
    }

    cout << sala << endl;

    return 0;
}
