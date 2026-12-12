#include <bits/stdc++.h>

using namespace std;

void get(string s, long long& acc) {
    if (s.back() != 'c') {
        acc += stoll(s.substr(12));
    } else {
        if (s[6] == '-') {
            long long sal = 0;
            for (int i = 7; i < s.size(); ++i) {
                if (isdigit(s[i])) {
                    sal = sal * 10 + (s[i] - '0');
                } else {
                    break;
                }
            }
            acc = -sal - acc;
        } else {
            long long sal = 0;
            for (int i = 6; i < s.size(); ++i) {
                if (isdigit(s[i])) {
                    sal = sal * 10 + (s[i] - '0');
                } else {
                    break;
                }
            }
            acc = sal - acc;
        }
    }
}

void get2(string s, long long acc, multiset<long long>& poss, long long mini, long long maxi) {
    poss.erase(poss.find(acc));

    if (s.back() != 'c') {
        long long mal = stoll(s.substr(12));
        if (mini <= (acc - mal) && (acc - mal) <= maxi) {
            poss.insert(acc - mal);
        }
    } else {
        if (s[6] == '-') {
            long long sal = 0;
            for (int i = 7; i < s.size(); ++i) {
                if (isdigit(s[i])) {
                    sal = sal * 10 + (s[i] - '0');
                } else {
                    break;
                }
            }
            if (mini <= (sal - acc) && (sal - acc) <= maxi) poss.insert(sal - acc);
        } else {

            long long sal = 0;
            for (int i = 6; i < s.size(); ++i) {
                if (isdigit(s[i])) {
                    sal = sal * 10 + (s[i] - '0');
                } else {
                    break;
                }
            }
            if (mini <= (sal - acc) && (sal - acc) <= maxi) poss.insert(sal - acc);
        }
    }

}

pair<long long, long long> get3(string s, pair<long long, long long> iv) {
    if (s.back() != 'c') {
        long long mal = stoll(s.substr(12));
        return {iv.first - mal, iv.second - mal};
    }

    long long sal = 0;
    for (int i = s[6] == '-' ? 7 : 6; i < s.size(); ++i) {
        if (isdigit(s[i])) {
            sal = sal * 10 + (s[i] - '0');
        } else {
            break;
        }
    }
    if (s[6] == '-') sal = -sal;

    return {sal - iv.second, sal - iv.first};
}

void add(vector<pair<long long, long long>>& v, long long l, long long r) {
    if (l <= r) v.push_back({l, r});
}

vector<pair<long long, long long>> norm(vector<pair<long long, long long>> v) {
    sort(v.begin(), v.end());

    vector<pair<long long, long long>> jan;
    for (auto [l, r] : v) {
        if (!jan.empty() && l <= jan.back().second + 1) {
            jan.back().second = max(jan.back().second, r);
        } else {
            jan.push_back({l, r});
        }
    }

    return jan;
}

vector<string> san;

long long f(long long x) {
    long long acc = x;

    for (string s: san) {
        if (s.find("if") != string::npos) {
            auto sal1 = s.find('<');
            auto sal2 = s.find('>');

            string juk = s.substr(0, s.find('i') - 1);

            if (sal1 != string::npos && acc < stoll(s.substr(sal1 + 2))) {
                get(juk, acc);
            } else if (sal2 != string::npos && acc > stoll(s.substr(sal2 + 2))) {
                get(juk, acc);
            }
        } else {
            get(s, acc);
        }
    }

    return acc;
}

int main() {

    string s;

    while (getline(cin, s)) {
        if (!s.empty()) san.push_back(s);
    }

    int n = san.size();

    // cout << f(469) << endl;

    vector<pair<long long, long long>> poss = {{2026, 2026}};

    for (int i = n - 1; i >= 0; i--) {
        s = san[i];
        vector<pair<long long, long long>> nxt;

        if (s.find("if") != string::npos) {
            auto sal1 = s.find('<');
            auto sal2 = s.find('>');

            string juk = s.substr(0, s.find('i') - 1);

            if (sal1 != string::npos) {
                long long lim = stoll(s.substr(sal1 + 2));

                for (auto [l, r] : poss) {
                    add(nxt, max(l, lim), r);
                    auto [a, b] = get3(juk, {l, r});
                    add(nxt, a, min(b, lim - 1));
                }
            } else if (sal2 != string::npos) {
                long long lim = stoll(s.substr(sal2 + 2));

                for (auto [l, r] : poss) {
                    add(nxt, l, min(r, lim));
                    auto [a, b] = get3(juk, {l, r});
                    add(nxt, max(a, lim + 1), b);
                }
            }
        } else {
            for (auto [l, r] : poss) {
                auto [a, b] = get3(s, {l, r});
                add(nxt, a, b);
            }
        }

        poss = norm(nxt);

        cout << poss.size() << endl;
    }

    long long tot = 0;
    for (auto [l, r] : poss) {
        tot += r - l + 1;
    }
    cout << "total: " << tot << endl;

    return 0;
}