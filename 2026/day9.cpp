#include <bits/stdc++.h>

using namespace std;

int tox[] = {1, -1, 0, 0};
int toy[] = {0, 0, 1, -1};

int main() {
    vector<string> v;
    string s;

    while (getline(cin, s)) {
        v.push_back(s);
    }

    int n = v.size();
    int m = v[0].size();

    map<pair<int, int>, set<pair<int, int>>> poss;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (v[i][j] == 'F') {
                poss[{i, j}].insert({i + 1, j});
                poss[{i, j}].insert({i, j + 1});
            } else if (v[i][j] == '7') {
                poss[{i, j}].insert({i + 1, j});
                poss[{i, j}].insert({i, j - 1});
            } else if (v[i][j] == 'L') {
                poss[{i, j}].insert({i - 1, j});
                poss[{i, j}].insert({i, j + 1});
            } else if (v[i][j] == 'J') {
                poss[{i, j}].insert({i - 1, j});
                poss[{i, j}].insert({i, j - 1});
            } else if (v[i][j] == '|') {
                poss[{i, j}].insert({i - 1, j});
                poss[{i, j}].insert({i + 1, j});
            } else if (v[i][j] == '-') {
                poss[{i, j}].insert({i, j + 1});
                poss[{i, j}].insert({i, j - 1});
            }
        }
    }

    while (true) {
        int bef = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (v[i][j] == '.' && poss[{i, j}].size() != 2) {

                    vector<pair<int, int>> must, all;

                    for (int k = 0; k < 4; k++) {
                        int nx = i + tox[k];
                        int ny = j + toy[k];

                        if (nx >= 0 && nx < n && ny >= 0 && ny < m && v[nx][ny] != '#') {
                            if (poss[{nx, ny}].contains({i, j})) {
                                must.push_back({nx, ny});
                            } else if (v[i][j] == '.' && poss[{nx, ny}].size() != 2) {
                                all.push_back({nx, ny});
                            }
                        }
                    }

                    if (must.size() == 2) {
                        bef++;
                        poss[{i, j}].insert(must[0]);
                        poss[{i, j}].insert(must[1]);
                    } else if (must.size() >= 3) {
                        cout << "SHOULDNT HAPPEN!!!" << endl;
                        return 0;
                    } else if (must.size() + all.size() == 2) {
                        bef++;
                        for (auto sal: must) { poss[{i, j}].insert(sal); }
                        for (auto sal: all) { poss[{i, j}].insert(sal); }
                    }

                }
            }
        }
        cout << bef << endl;
        if (!bef) break;
    }

    long long ans = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (poss[{i, j}].size() == 2) {
                vector maa(poss[{i, j}].begin(), poss[{i, j}].end());

                if (maa[0] == make_pair(i - 1, j) && maa[1] == make_pair(i + 1, j)) {
                    ans += 2 * (1 + i + j * 1000);
                    cout << '|';
                } else if (maa[0] == make_pair(i, j - 1) && maa[1] == make_pair(i, j + 1)) {
                    ans += 3 * (1 + i + j * 1000);
                    cout << '-';
                } else if (maa[0] == make_pair(i, j + 1)  && maa[1] == make_pair(i + 1, j)) {
                    ans += 5 * (1 + i + j * 1000);
                    cout << 'F';
                } else if (maa[0] == make_pair(i, j - 1) && maa[1] == make_pair(i + 1, j)) {
                    ans += 7 * (1 + i + j * 1000);
                    cout << '7';
                } else if (maa[0] == make_pair(i - 1, j) && maa[1] == make_pair(i, j + 1)) {
                    ans += 11 * (1 + i + j * 1000);
                    cout << 'L';
                } else {
                    ans += 13 * (1 + i + j * 1000);
                    cout << 'J';
                }
            } else {
                cout << v[i][j];
            }
        }
        cout << endl;
    }

    cout << "ans: " << ans << endl;

    return 0;
}