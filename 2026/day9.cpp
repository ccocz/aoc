#include <bits/stdc++.h>
#include <z3++.h>

using namespace std;

int tox[] = {1, -1, 0, 0};
int toy[] = {0, 0, 1, -1};

int totall = 0;

bool ok(vector<string>& grid, int x, int y) {
    return x >= 0 && x < grid.size() && y >= 0 && y < grid[0].size() && grid[x][y] != '#';
}

bool go(vector<string>& grid, map<pair<int, int>, set<pair<int, int>>>& poss, bool cyc) {
    int n = grid.size(), m = grid[0].size();

    z3::context c;
    z3::solver sol(c);

    map<pair<pair<int, int>, pair<int, int>>, int> id;
    vector<pair<pair<int, int>, pair<int, int>>> ends;
    z3::expr_vector e(c);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!ok(grid, i, j)) continue;
            for (int k = 0; k < 4; k += 2) {
                int nx = i + tox[k], ny = j + toy[k];
                if (!ok(grid, nx, ny)) continue;
                id[{{i, j}, {nx, ny}}] = id[{{nx, ny}, {i, j}}] = e.size();
                ends.push_back({{i, j}, {nx, ny}});
                e.push_back(c.bool_const(("e" + to_string(e.size())).c_str()));
            }
        }
    }

    z3::expr_vector bs(c);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!ok(grid, i, j)) continue;

            z3::expr_vector es(c);
            for (int k = 0; k < 4; k++) {
                int nx = i + tox[k], ny = j + toy[k];
                if (ok(grid, nx, ny)) es.push_back(e[id[{{i, j}, {nx, ny}}]]);
            }

            if (poss[{i, j}].size() == 2) {
                for (auto [x, y] : poss[{i, j}]) {
                    if (!ok(grid, x, y)) return false;
                }
                for (int k = 0; k < 4; k++) {
                    int nx = i + tox[k], ny = j + toy[k];
                    if (!ok(grid, nx, ny)) continue;
                    auto ed = e[id[{{i, j}, {nx, ny}}]];
                    sol.add(poss[{i, j}].contains({nx, ny}) ? ed : !ed);
                }
            }

            if (cyc) {
                vector<int> co(es.size(), 1);
                sol.add(z3::pbeq(es, co.data(), 2));
            } else {
                auto b = c.bool_const(("b" + to_string(i) + "_" + to_string(j)).c_str());
                if (i == 0 && j == 0) sol.add(b);
                else bs.push_back(b);
                es.push_back(b);
                vector<int> co(es.size(), 1);
                sol.add(z3::pbeq(es, co.data(), 2));
            }
        }
    }

    if (!cyc) {
        vector<int> co(bs.size(), 1);
        sol.add(z3::pbeq(bs, co.data(), 1));
    }

    while (true) {
        if (sol.check() != z3::sat) return false;
        auto mo = sol.get_model();

        map<pair<int, int>, vector<pair<int, int>>> adj;
        for (int k = 0; k < e.size(); k++) {
            if (mo.eval(e[k], true).is_true()) {
                adj[ends[k].first].push_back(ends[k].second);
                adj[ends[k].second].push_back(ends[k].first);
            }
        }

        map<pair<int, int>, int> comp;
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (!ok(grid, i, j) || comp.contains({i, j})) continue;
                vector<pair<int, int>> st = {{i, j}};
                comp[{i, j}] = cnt;
                while (!st.empty()) {
                    auto now = st.back();
                    st.pop_back();
                    for (auto nb : adj[now]) {
                        if (!comp.contains(nb)) {
                            comp[nb] = cnt;
                            st.push_back(nb);
                        }
                    }
                }
                cnt++;
            }
        }

        if (cnt == 1) {
            for (auto& [now, nbs] : adj) {
                poss[now] = set<pair<int, int>>(nbs.begin(), nbs.end());
            }
            return true;
        }

        vector<z3::expr_vector> cut;
        for (int k = 0; k < cnt; k++) cut.push_back(z3::expr_vector(c));
        for (int k = 0; k < e.size(); k++) {
            int x = comp[ends[k].first], y = comp[ends[k].second];
            if (x != y) {
                cut[x].push_back(e[k]);
                cut[y].push_back(e[k]);
            }
        }
        for (int k = 0; k < cnt; k++) {
            sol.add(z3::atleast(cut[k], cyc ? 2 : 1));
        }
    }
}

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
            totall += v[i][j] != '#';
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
                               // if (i == 0 && j == 8) cout << "ahahah: " << k << " " << must.size() << endl;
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

                    cout << "[" << must.size() << "," << all.size() << "]";
                } else {
                   cout << "[0,0]";
                }
            }
            cout << endl;
        }
        cout << "=====" << endl;
        // cout << bef << endl;
        if (!bef) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    // if (poss[{i, j}].size() == 2) {
                    //     cout << i << " " << j << ": ";
                    //     for (auto sal : poss[{i, j}]) {
                    //         cout << sal.first << "x" << sal.second << " ";
                    //     }
                    //     cout << endl;
                    // }
                    // cout << poss[{i, j}].size() << " ";
                }
               // cout << endl;
            }
            break;
        };
    }

    long long ans = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (poss[{i, j}].size() == 2) {
                vector maa(poss[{i, j}].begin(), poss[{i, j}].end());

                if (maa[0] == make_pair(i - 1, j) && maa[1] == make_pair(i + 1, j)) {
                    ans += 2 * (1 + i + j * 1000);
                    v[i][j] = '|';
                    // cout << '|';
                } else if (maa[0] == make_pair(i, j - 1) && maa[1] == make_pair(i, j + 1)) {
                    ans += 3 * (1 + i + j * 1000);
                    v[i][j] = '-';
                    // cout << '-';
                } else if (maa[0] == make_pair(i, j + 1)  && maa[1] == make_pair(i + 1, j)) {
                    ans += 5 * (1 + i + j * 1000);
                    v[i][j] = 'F';
                    // cout << 'F';
                } else if (maa[0] == make_pair(i, j - 1) && maa[1] == make_pair(i + 1, j)) {
                    ans += 7 * (1 + i + j * 1000);
                    v[i][j] = '7';
                    // cout << '7';
                } else if (maa[0] == make_pair(i - 1, j) && maa[1] == make_pair(i, j + 1)) {
                    ans += 11 * (1 + i + j * 1000);
                    v[i][j] = 'L';
                    // cout << 'L';
                } else {
                    ans += 13 * (1 + i + j * 1000);
                    v[i][j] = 'J';
                    // cout << 'J';
                }
            }
            cout << v[i][j];
        }
        cout << endl;
    }

    cout << "ans: " << ans << endl;

    if (!go(v, poss, true) && !go(v, poss, false)) {
        cout << "no path" << endl;
        return 0;
    }

    cout << "solved:" << endl;
    ans = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (poss[{i, j}].size() == 2) {
                vector maa(poss[{i, j}].begin(), poss[{i, j}].end());

                if (maa[0] == make_pair(i - 1, j) && maa[1] == make_pair(i + 1, j)) {
                    ans += 2 * (1 + i + j * 1000);
                    v[i][j] = '|';
                    // cout << '|';
                } else if (maa[0] == make_pair(i, j - 1) && maa[1] == make_pair(i, j + 1)) {
                    ans += 3 * (1 + i + j * 1000);
                    v[i][j] = '-';
                    // cout << '-';
                } else if (maa[0] == make_pair(i, j + 1)  && maa[1] == make_pair(i + 1, j)) {
                    ans += 5 * (1 + i + j * 1000);
                    v[i][j] = 'F';
                    // cout << 'F';
                } else if (maa[0] == make_pair(i, j - 1) && maa[1] == make_pair(i + 1, j)) {
                    ans += 7 * (1 + i + j * 1000);
                    v[i][j] = '7';
                    // cout << '7';
                } else if (maa[0] == make_pair(i - 1, j) && maa[1] == make_pair(i, j + 1)) {
                    ans += 11 * (1 + i + j * 1000);
                    v[i][j] = 'L';
                    // cout << 'L';
                } else {
                    ans += 13 * (1 + i + j * 1000);
                    v[i][j] = 'J';
                    // cout << 'J';
                }
            }
            cout << v[i][j];
        }
        cout << endl;
    }

    cout << "ans: " << ans << endl;

    return 0;
}
