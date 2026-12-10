#include <bits/stdc++.h>

using namespace std;

int tox[] = {1, -1, 0, 0};
int toy[] = {0, 0, 1, -1};

struct VectorHasher {
    int operator()(const vector<int> &V) const {
        int hash = V.size();
        for(auto &i : V) {
            hash ^= i + 0x9e3779b9 + (hash << 6) + (hash >> 2);
        }
        return hash;
    }
};

int solve2(vector<string> &grid) {
    queue<vector<int>> bfs;
    unordered_map<vector<int>, int, VectorHasher> dist;

    int n = grid.size(), m = grid[0].size();
    vector<int> init;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '@') {
                init.push_back(i);
                init.push_back(j);
            }
        }
    }

    bfs.push(init);
    dist[init] = 0;

    int mal = 0;

    while (!bfs.empty()) {
        auto sal = bfs.front();
        bfs.pop();

        bool ok = true;
        for (int i = 0; i < sal.size(); i += 2) {
            ok &= grid[sal[i]][sal[i + 1]] == 'S';
        }

        if (ok) {
            return dist[sal];
        }

        for (int i = 0; i < 4; i++) {
            vector<int> nxt;

            for (int j = 0; j < sal.size(); j += 2) {
                int nx = sal[j] + tox[i];
                int ny = sal[j + 1] + toy[i];

                if (!(nx >= 0
                    && nx < n
                    && ny >= 0
                    && ny < m
                    && (grid[nx][ny] != '#'))) {
                    nx = sal[j]; ny = sal[j + 1];
                }

                nxt.push_back(nx);
                nxt.push_back(ny);
            }

            if (!dist.contains(nxt)) {
                dist[nxt] = dist[sal] + 1;
                bfs.push(nxt);
            }
        }
    }

    return mal;
}

int main() {
    string s;
    vector<string> v;

    long long ans = 1;

    while (getline(cin, s)) {
        if (s.empty()) {
            cout << solve2(v) << endl;;
            v.clear();
        } else {
            v.push_back(s);
        }
    }

    cout << solve2(v) << endl;;


    return 0;
}