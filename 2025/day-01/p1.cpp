#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <regex>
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
    ll total = 50;
    ll zeros = 0;

    while (getline(infile, line)) {
        if (!line.empty()) {
            int dir = line[0] == 'L' ? -1 : 1;
            int degrees = stoi(line.substr(1));
            total += dir * degrees;
            total %= 100;
            if (total == 0)
                zeros++;
        }
    }

    cout << zeros << "\n";

    return 0;
}