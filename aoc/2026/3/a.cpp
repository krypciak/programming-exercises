#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  const int W = 3334;
  const int H = W;
  array<bitset<W>, H> grid;
  string str;
  int h;
  int w;
  vector<vector<int>> treesByY(H);
  vector<vector<int>> nextIndexToTreesByY(H, vector<int>(W));
  for (h = 0; cin >> str; h++) {
    w = (int)str.size();
    for (int x = 0; x < w; x++) {
      bool hasTree = str[x] == '#';
      grid[h][x] = hasTree;
      nextIndexToTreesByY[h][x] = treesByY[h].size();
      if (hasTree) treesByY[h].push_back(x);
    }
    nextIndexToTreesByY[h][w] = treesByY[h].size();
  }

  ll res = 0;
  for (int y = 0; y < h; y++) {
    for (int x : treesByY[y]) {
      const int to = min(w-x, h-y);
      for (int w = 1; w < to; w++) {
        int x1 = x+w;
        int y1 = y+w;
        res += grid[y1][x1] and 
               grid[y ][x1] and 
               grid[y1][x ];
      }
    }
  }
  if (isPart2) {
    for (int y = 0; y < h; y++) {
      for (int x : treesByY[y]) {
        for (int y1 = y+1; y1 < h; y1++) {
          for (int i = nextIndexToTreesByY[y1][x+1]; i < (int)treesByY[y1].size(); i++) {
            int x1 = treesByY[y1][i];
            int x2 = x - (y1-y),  y2 = y + (x1-x);
            int x3 = x2 + (x1-x), y3 = y2 + (y1-y);
            if (x2 < 0 or y2 < 0 or x2 >= w or y2 >= h) continue;
            if (x3 < 0 or y3 < 0 or x3 >= w or y3 >= h) continue;
            res += grid[y2][x2] and 
                   grid[y3][x3];
          }
        }
      }
    }
  }

  cout << res << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout, true); }
#else
#include "../../../tester.h"
int main() {
  test("part1ex", true, false);
  test("part1", true, false);
  test("part2ex", true, true);
  test("part2ex2", true, true);
  test("part2ex3", true, true);
  test("part2ex4", true, true);
  test("part2ex5", true, true);
  test("part2", true, true);
  return 0;
}
#endif
