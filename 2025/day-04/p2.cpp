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

vector<pair<int, int>> directions = {
    {0, 1}, {1, 0}, {0, -1}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

vector<vector<int>> construct(const vector<string> &lines)
{
    vector<vector<int>> board(lines.size(), vector<int>(lines[0].size(), 0));

    for (size_t i = 0; i < lines.size(); ++i) {
        for (size_t j = 0; j < lines[i].size(); ++j) {
            if (lines[i][j] == '@')
                board[i][j] = 1;
        }
    }

    return board;
}

ll tot = 0;

void remove(vector<vector<int>> &board, int i, int j)
{
    if (board[i][j] != 1) return;

    int rows = board.size();
    int cols = board[0].size();
    int count = 0;

    for (const auto &[dx, dy] : directions) {
        int ni = i + dx;
        int nj = j + dy;
        if (ni >= 0 && ni < rows && nj >= 0 && nj < cols) {
            if (board[ni][nj] == 1) {
                count++;
            }
        }
    }
    if (count >= 4) return;

    board[i][j] = -1;
    tot++;

    for (const auto &[dx, dy] : directions) {
        int ni = i + dx;
        int nj = j + dy;
        if (ni >= 0 && ni < rows && nj >= 0 && nj < cols) {
            remove(board, ni, nj);
        }
    }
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

    vector<vector<int>> board = construct(lines);

    int rows = board.size();
    int cols = board[0].size();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            remove(board, i, j);
        }
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if(board[i][j] == -1) {
                cout << "x";
            }
            else if(board[i][j] == 1) {
                cout << "@";
            }
            else {
                cout << ".";
            }
        }
        cout << "\n";
    }

    cout << tot << "\n";
}