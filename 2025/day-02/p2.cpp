#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <regex>
#include <string>
#include <vector>
#define ll long long int
using namespace std;

ll next_gen(ll a)
{
    if (a <= 11)
        return 11;

    string s = to_string(a);
    ll m = __INT64_MAX__;

    ll l = s.length();
    if (s.length() % 2 == 1)
        l++;

    for (int i = l / 2 - 1; i >= 0; i--) {
        ll d = pow(10, l / 2 + i);
        string to = to_string(a / d);
        string t;

        do {
            t = to;

            for (int j = to.length(); j < s.length(); j += to.length()) {
                t = t + to;
            }

            if (stoll(t) < a)
                to = to_string(stoll(to) + 1);
        } while (stoll(t) < a);

        m = min(m, stoll(t));
    }

    return m;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream infile("input.txt");
    string line;

    getline(infile, line);
    int s = -1;
    int prev = 0;

    ll su = 0;

    while ((s = line.find(',', s + 1)) != string::npos) {
        int d = line.find('-', prev);
        ll a = stoll(line.substr(prev, d));
        ll b = stoll(line.substr(d + 1, s));

        ll n = next_gen(a);
        while (n <= b) {
            su += n;

            n = next_gen(n + 1);
        }

        prev = s + 1;
    }
    int d = line.find('-', prev);
    ll a = stoll(line.substr(prev, d));
    ll b = stoll(line.substr(d + 1, s));

    ll n = next_gen(a);
    while (n <= b) {
        su += n;

        n = next_gen(n + 1);
    }

    prev = s + 1;

    cout << su << "\n";

    return 0;
}