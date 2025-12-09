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

    int mode = 0;
    vector<pair<ll, ll>> ranges;
    int found = 0;

    for (auto &l : lines) {
        if (l.empty()) {
            mode = 1;
            continue;
        }

        if (mode == 0) {
            int d = l.find('-');
            ll a = stoll(l.substr(0, d));
            ll b = stoll(l.substr(d + 1));
            ranges.push_back({a, b});
        }
        else {
            ll n = stoll(l);

            for (auto &r : ranges) {
                ll a = r.first;
                ll b = r.second;

                if (a <= n && b >= n) {
                    found++;
                    break;
                }
            }

        }
    }

    cout << found << '\n';
}