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
            
            ll prev = total;
            zeros += degrees / 100;
            degrees %= 100;

            total += dir * degrees;
            if (total < 0) total += 100;
            total %= 100;

            if(prev == 0) continue;
            if(total == 0) {
                zeros++;
                continue;
            }
            if (dir == -1 && prev < total) {
                zeros++;
            }
            if (dir == 1 && prev > total) {
                zeros++;
            }
            
        }
    }

    cout << zeros << "\n";

    return 0;
}