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

    for (auto &l : lines) {
        if (l.empty()) {
            break;
        }

        int d = l.find('-');
        ll a = stoll(l.substr(0, d));
        ll b = stoll(l.substr(d + 1));
        ranges.push_back({a, b});
    }

    sort(ranges.begin(), ranges.end());

    ll total = 0;
    ll highest = 0;

    for (auto [i, j] : ranges) {
        if (highest > j)
            continue;

        if (i > highest) {
            total += j - i + 1;
        }
        else
            total += j - highest;

        highest = j;
    }

    cout << total << "\n";
}