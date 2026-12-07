#include <bits/stdc++.h>
#define ll long long int
using namespace std;

vector<vector<int>> make_grid(vector<string> &lines)
{
    vector<vector<int>> grid(lines.size(), vector<int>(lines[0].size()));

    for (int i = 0; i < lines.size(); i++) {
        string line = lines[i];
        int comma = line.find(",");
        int x = stoi(line.substr(0, comma));
        int y = stoi(line.substr(comma));

        grid[x][y] = 1;
    }

    return grid;
}

vector<int> parse_coord(string line)
{
    int c = line.find(",");
    int x = stoi(line.substr(0, c));
    int y = stoi(line.substr(c + 1));

    vector<int> coord;
    coord.push_back(x);
    coord.push_back(y);

    return coord;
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

    int n = lines.size();

    vector<vector<int>> coords;
    for (int i = 0; i < n; i++) {
        vector<int> t = parse_coord(lines[i]);
        coords.push_back(t);
    }

    ll largest = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ll difx = abs(coords[i][0] - coords[j][0]) + 1;
            ll dify = abs(coords[i][1] - coords[j][1]) + 1;
            ll area = difx * dify;
            if (area > largest) {
                largest = area;
                cout << lines[i] << " " << lines[j] << " " << area << "\n";
            }
        }
    }

    cout << largest << '\n';
}