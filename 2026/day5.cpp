#include <bits/stdc++.h>

using namespace std;

void solve(int which, set<int>& obt, int curr) {
    if (log10(curr) + 1 >= 5 || obt.contains(curr)) {
        return;
    }

    obt.insert(curr);

    solve(which + 1, obt, curr * 6); // [*6]

    int malam = 0, salam = curr, gul = 1;
    while (salam) {
        if (salam % 10 == 1) malam += gul * 9;
        else malam += gul * (salam % 10);

        gul *= 10;
        salam /= 10;
    }
    solve(which + 1, obt, malam); // [1->9]

    solve(which + 1, obt, curr * 10 + 9); // [9]
    solve(which + 1, obt, curr * 10 + 3); // [3]

    int mala = (curr == 0 ? 4 : 0), sala = curr;
    gul = 1;
    while (sala) {
        if (sala % 10 == 0) mala += gul * 4;
        else mala += gul * (sala % 10);

        sala /= 10;
        gul *= 10;
    }

    solve(which + 1, obt, mala); // [0->4]

    int sal = curr, jan = 0;
    gul = 1;
    while (sal) {
        jan += gul * (sal % 8);
        sal /= 8;
        gul *= 10;
    }
    solve(which + 1, obt, jan); // [oct]

    solve(which + 1, obt, curr / 10); // [bksp]

    solve(which + 1, obt, curr / 3); // [/3]
    solve(which + 1, obt, curr * 5); // [*5]
}

int main() {
    set<int> mal;
    solve(0, mal, 0);

    long long sum = 0;
    for (int x : mal) {
        sum += x;
    }
    cout << sum << endl;

    return 0;
}
