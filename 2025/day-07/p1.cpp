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

vector<vector<int>> construct(const vector<string> &lines)
{
    vector<vector<int>> board(lines.size(), vector<int>(lines[0].size(), 0));

    for (size_t i = 0; i < lines.size(); ++i) {
        for (size_t j = 0; j < lines[i].size(); ++j) {
            if (lines[i][j] == 'S')
                board[i][j] = 1;
            else if (lines[i][j] == '^')
                board[i][j] = 2;
        }
    }

    return board;
}

vector<vector<int>> grid;
vector<vector<int>> alr;
ll splits = 0;

void simulate(int x, int y)
{
    if (x < 0 || x >= grid.size() || y < 0 || y >= grid[0].size())
        return;

    if (alr[x][y] != 0)
        return;

    vector<pair<int, int>> newbs;

    for (int i = x; i < grid.size(); i++) {
        if (grid[i][y] == 2) {
            newbs.push_back({i, y - 1});
            newbs.push_back({i, y + 1});
            break;
        }
        else if (alr[i][y] == 1)
            break;
        else {
            alr[i][y] = 1;
        }
    }

    int newc = 0;
    for (auto [i, j] : newbs) {
        if (alr[i][j] == 0)
            newc = 1;
        simulate(i, j);
    }
    splits += newc;
}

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

    grid = construct(lines);
    int x, y;

    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[0].size(); j++) {
            if (grid[i][j] == 1)
                x = i, y = j;
        }
    }
    vector<vector<int>> temp(lines.size(), vector<int>(lines[0].size(), 0));
    alr = temp;

    simulate(x, y);
    cout << splits << "\n";
}