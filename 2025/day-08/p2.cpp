#include <bits/stdc++.h>
#define ll long long int
using namespace std;

vector<ll> parse_coord(string line)
{
    int c1 = line.find(",");
    int c2 = line.find(",", c1 + 1);
    vector<ll> coords;
    coords.push_back(stoll(line.substr(0, c1)));
    coords.push_back((stoll(line.substr(c1 + 1, c2))));
    coords.push_back(stoll(line.substr(c2 + 1)));
    return coords;
}

int find(int i, vector<int> &dsu)
{
    if (dsu[i] == i)
        return i;
    return find(dsu[i], dsu);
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

    priority_queue<pair<ll, pair<int, int>>, vector<pair<ll, pair<int, int>>>, greater<pair<ll, pair<int, int>>>> h;

    for (int i = 0; i < n; i++) {
        vector<ll> coord = parse_coord(lines[i]);

        for (int j = i + 1; j < n; j++) {
            vector<ll> coords = parse_coord(lines[j]);

            ll dist = pow(coords[0] - coord[0], 2) + pow(coords[1] - coord[1], 2) + pow(coords[2] - coord[2], 2);

            h.push({dist, {i, j}});
        }
    }

    vector<int> joins(n);
    vector<ll> parents(n, 1);
    for (int i = 0; i < n; i++)
        joins[i] = i;

    int s = h.size();
    for (int i = 0; i < s; i++) {
        auto [dist, inds] = h.top();
        h.pop();
        auto [x, y] = inds;

        int xp = find(x, joins);
        int yp = find(y, joins);
        if (xp != yp) {
            parents[yp] += parents[xp];
            joins[xp] = yp;
        }

        if (parents[yp] == n) {
            vector<ll> c1 = parse_coord(lines[x]);
            vector<ll> c2 = parse_coord(lines[y]);

            cout << c1[0] * c2[0] << '\n';
            break;
        }
    }
}