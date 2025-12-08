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
    ll s = 0;

    while (getline(infile, line)) {
        string joltage;
        int last_ind = -1;

        while (joltage.length() < 12) {
            int ind = last_ind + 1;
            int m = 0;

            for (int i = last_ind + 1; i < line.length() - 11 + joltage.length(); i++) {
                if (line[i] > m) {
                    m = line[i];
                    ind = i;
                }
            }
            joltage += line[ind];
            last_ind = ind;
        }
        cout << joltage << "\n";
        s += stoll(joltage);
    }

    cout << s << "\n";
}