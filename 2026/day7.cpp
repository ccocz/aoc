#include <bits/stdc++.h>
#include <z3++.h>

using namespace std;

int main() {
    string s;

    z3::context con;
    z3::solver solver(con);

    while (getline(cin, s)) {
        stringstream ss(s);
        string mal;

        vector<string> tokens;
        while (ss >> mal) {
            tokens.push_back(mal);
        }

        if (tokens[2] == "at") {
            stringstream mala(tokens[3]);
            int x, y;
            char c;
            mala >> x >> c >> y;

            z3::expr p1_x = con.real_const((tokens[0] + "_x").c_str());
            z3::expr p1_y = con.real_const((tokens[0] + "_y").c_str());

            solver.add(p1_x == x);
            solver.add(p1_y == y);
        }

        if (tokens[2] == "between") {
            z3::expr mid_x = con.real_const((tokens[0] + "_x").c_str());
            z3::expr mid_y = con.real_const((tokens[0] + "_y").c_str());

            z3::expr left_x = con.real_const((tokens[3] + "_x").c_str());
            z3::expr left_y = con.real_const((tokens[3] + "_y").c_str());

            z3::expr right_x = con.real_const((tokens[5] + "_x").c_str());
            z3::expr right_y = con.real_const((tokens[5] + "_y").c_str());

            solver.add(mid_x == (left_x + right_x) / 2 && mid_y == (left_y + right_y) / 2);
        }

        if (tokens[3] == "from") {
            stringstream mala(tokens[2]);
            int x, y;
            char c;
            mala >> x >> c >> y;

            z3::expr from_x = con.real_const((tokens[0] + "_x").c_str());
            z3::expr from_y = con.real_const((tokens[0] + "_y").c_str());

            z3::expr to_x = con.real_const((tokens.back() + "_x").c_str());
            z3::expr to_y = con.real_const((tokens.back() + "_y").c_str());

            solver.add(from_x == (to_x + x) && from_y == (to_y + y));
        }
    }

    if (solver.check() == z3::sat) {
        std::cout << solver.get_model() << endl;
    }

    return 0;
}

