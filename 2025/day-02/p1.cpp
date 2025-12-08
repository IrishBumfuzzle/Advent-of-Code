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
    string s = to_string(a);
    if (s.length() % 2 == 1) {

        a = pow(10, s.length());
        s = to_string(a);
    }

    ll d = pow(10, s.length() / 2);
    string t = to_string(a / d);
    ll f = stoll(t + t);
    if (f >= a)
        return f;

    while (f < a) {
        t = to_string(stoll(t) + 1);
        f = stoll(t + t);
    }
    return f;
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

    // Process the last range after the final comma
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