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
        int max_index = -1;
        int m = 0;

        for (int c = 0; c < line.size() - 1; c++) {
            if (line[c] > m) {
                m = line[c];
                max_index = c;
            }
        }

        int max2 = 0;
        m = 0;
        for (int i = max_index + 1; i < line.size(); i++) {
            if (line[i] > m) {
                m = line[i];
                max2 = i;
            }
        }
        
        s += stoll(line.substr(max_index, 1) + line.substr(max2, 1));
    }

    cout << s << "\n";
}