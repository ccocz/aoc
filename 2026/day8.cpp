#include <bits/stdc++.h>

using namespace std;

int main() {
    string mal = "qsjdpkmv";
    long long start = 100000000001457, len = 16;
    long long i = 0, ll = mal.length();
    long long sal = start;

    long long malj = mal.length(), malk = 0;
    while (malj < start) {
        malj += malk++;
    }
    malk--;

    while (ll < start + len) {
        long long end = ll + i;

        if (end > start || ll <= malk + malk) {
            auto sal = mal.substr(i, i + 1);
            ranges::reverse(sal);
            mal += sal;
        } else {
            sal -= (i + 1);
        }

        ll += i + 1;
        i++;
    }

    cout << mal.substr(sal - 1, len) << endl;

    return 0;
}