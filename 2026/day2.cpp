#include <bits/stdc++.h>

using namespace std;

int dist(char c, char d) {
    string sal = "roygbv";

    int pos = sal.find(d);
    int pos2 = sal.find(c);

    pos -= pos2;

    return (pos - pos2) > 0 ? (pos - pos2) : 6 + (pos - pos2);
}

int main() {
    string s, mal = "";
    while (getline(cin, s)) {
        mal += s;
    }

    int ans = 0;
    char now = 'r';

    for (int i = 0; i < mal.size(); ++i) {
        int maxi = -1;
        int nxt = 0;
        for (int j = 0; j < mal.size(); ++j) {
            if (mal[j] != 'x' && dist(now, mal[j]) > maxi) {
                maxi = dist(now, mal[j]);
                nxt = j;
            }
        }

        ans += maxi;
        now = mal[nxt];
        mal[nxt] = 'x';
    }

    cout << ans << endl;
    return 0;
}
