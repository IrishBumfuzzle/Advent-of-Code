#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <regex>
#include <set>
#include <string>
#include <vector>
#define ll long long int
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream infile("input.txt");
    string line;
    vector<string> lines;

    while (getline(infile, line)) {
        lines.push_back(line);
    }

    vector<vector<string>> calcs(10, vector<string>(1));

    int max_line = 0;
    for (int i = 0; i < lines.size() - 1; i++)
        max_line = max((int)lines[i].size(), max_line);

    int col_ind = 0, col_col_ind = 0;

    for (int i = 0; i < max_line; i++) {
        int empty = 1;

        for (int j = 0; j < lines.size() - 1; j++) {
            line = lines[j];

            if (line[i] == ' ') {
                continue;
            }
            // if (calcs[col_ind][col_col_ind]) calcs[col_ind].resize(calcs[col_ind].size() + 1);

            calcs[col_ind][col_col_ind].push_back(line[i]);
            empty = 0;
        }

        col_col_ind++;
        if (empty) {
            col_col_ind = 0;
            col_ind++;
            calcs.resize(col_ind + 1);
        }
        calcs[col_ind].resize(col_col_ind + 1);
    }

    line = lines[lines.size() - 1];
    char o;
    stringstream l(line);
    int i = 0;
    ll ans = 0;

    vector<vector<ll>> calc_new(calcs.size());
    for (int i = 0; i < calcs.size(); i++) {
        calc_new[i].resize(calcs[i].size()-1);

        for (int j = 0; j < calcs[i].size()-1; j++) {
            calc_new[i][j] = stoll(calcs[i][j]);
        }
    }

    while (l >> o) {
        if (o == ' ')
            continue;

        if (o == '+') {
            ll opr = 0;
            for (ll j : calc_new[i]) {
                opr += j;
            }
            ans += opr;
        }
        else {
            ll opr = 1;
            for (ll j : calc_new[i]) {
                opr *= j;
            }
            ans += opr;
        }

        i++;
    }

    cout << ans << '\n';
}