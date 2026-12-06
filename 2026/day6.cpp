#include <bits/stdc++.h>

using namespace std;

int dist(int x, int y, unordered_map<int, set<int>>& grid) {
    unordered_set<int> vis;
    queue<pair<int, int>> q;

    q.push({x, 0});
    vis.insert(x);

    while (!q.empty()) {
        auto sal = q.front();
        q.pop();

        if (sal.first == y) return sal.second;

        for (auto adj : grid[sal.first]) {
            if (!vis.contains(adj)) {
                q.push({adj, sal.second + 1});
                vis.insert(adj);
            }
        }
    }
}

int tox[] = {1, -1, 0, 0};
int toy[] = {0, 0, 1, -1};

int which(vector<vector<int>>& layers, int x) {
    for (int i = 0; i < layers.size(); i++) {
        if (find(layers[i].begin(), layers[i].end(), x) != layers[i].end()) {
            return i + 1;
        }
    }
}

pair<int, int> turn(pair<int, int> p, int k) {
    int x = p.first, y = p.second;
    if (k >= 4) x = -x;

    for (int i = 0; i < k % 4; i++) {
        int t = x;
        x = -y;
        y = t;
    }

    return {x, y};
}

int main() {
    string s;

    unordered_map<int, set<int>> grid;

    while (cin >> s) {
        auto mal = s.find('-');
        int first = stoi(s.substr(0, mal));
        mal++;
        stringstream second(s.substr(mal));

        set<int> adj;
        char c;
        int mala;
        while (second >> mala) {
            adj.insert(mala);
            second >> c;
        }

        grid[first] = adj;
    }

    auto copy = grid;
    for (auto i : copy) {
        for (auto j : i.second) {
            grid[j].insert(i.first);
        }
    }

    int corner = 0;
    for (auto i : grid) {
        if (i.second.size() == 2) {
            corner = i.first;
            break;
        }
    }

    unordered_map<int, pair<int, int>> cords;
    map<pair<int, int>, int> at;

    cords[corner] = {0, 0};
    at[{0, 0}] = corner;

    int sal = corner, n = 1;
    while (true) {
        int mal = -1;
        for (int adj : grid[sal]) {
            if (!cords.contains(adj) && grid[adj].size() <= 3) {
                mal = adj;
                break;
            }
        }

        if (mal == -1) break;

        cords[mal] = {n, 0};
        at[{n, 0}] = mal;
        n++;
        sal = mal;

        if (grid[mal].size() == 2) break;
    }

    for (int y = 1; y < n; y++) {
        for (int x = 0; x < n; x++) {
            int up = at[{x, y - 1}];

            for (int adj : grid[up]) {
                if (!cords.contains(adj)) {
                    cords[adj] = {x, y};
                    at[{x, y}] = adj;
                }
            }
        }
    }

    vector<pair<int, int>> jan = {{47, 30}, {29, 59}, {56, 35}};

    for (int k = 0; k < 8; k++) {
        pair<int, int> a = turn(cords[1], k);
        pair<int, int> b = turn(cords[2], k);

        int ux = b.first - a.first, uy = b.second - a.second;
        int vx = jan[1].first - jan[0].first, vy = jan[1].second - jan[0].second;

        int gul = ux != 0 ? vx / ux : vy / uy;
        if (gul <= 0 || ux * gul != vx || uy * gul != vy) continue;

        int dx = jan[0].first - gul * a.first;
        int dy = jan[0].second - gul * a.second;

        pair<int, int> c = turn(cords[3], k);
        if (gul * c.first + dx != jan[2].first || gul * c.second + dy != jan[2].second) continue;

        pair<int, int> d = turn(cords[2026], k);
        cout << gul * d.first + dx << "," << gul * d.second + dy << endl;
    }

    return 0;
}
