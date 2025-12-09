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

    vector<vector<ll>> calcs;
    for (auto i = lines.begin(); i != lines.end() - 1; ++i) {
        line = *i;
        stringstream l(line);
        ll a = 0;
        int j = 0;
        int n = 0;

        if (calcs.size() == 0)
            n = 1;

        while (l >> a) {
            if (n) {
                vector<ll> temp;
                temp.push_back(a);
                calcs.push_back(temp);
            }
            else {
                calcs[j].push_back(a);
                j++;
            }
        }
    }

    line = lines[lines.size() - 1];
    char o;
    stringstream l(line);
    int i = 0;
    ll ans = 0;

    while (l >> o) {
        if (o == ' ')
            continue;

        if (o == '+') {
            ll opr = 0;
            for (ll j : calcs[i]) {
                opr += j;
            }
            ans += opr;
        }
        else {
            ll opr = 1;
            for (ll j : calcs[i]) {
                opr *= j;
            }
            ans += opr;
        }

        i++;
    }

    cout << ans << '\n';
}