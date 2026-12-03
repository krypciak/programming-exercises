// #include <bits/stdc++.h>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <print>
#include <iostream>
using namespace std;
using ll = long long;

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  vector<string> grid;
  string str;
  while (cin >> str) {
    grid.push_back(str);
  }
  int h = (int)grid.size();
  int w = (int)grid[0].size();

  ll res = 0;
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      if (grid[y][x] == '.') continue;
      for (int x1 = x+1, y1 = y+1; x1 < w and y1 < h; x1++, y1++) {
        res += grid[y1][x1] == '#' and 
               grid[y ][x1] == '#' and 
               grid[y1][x ] == '#';
      }
    }
  }
  if (isPart2) {
    for (int y = 0; y < h; y++) {
      for (int x = 0; x < w; x++) {
        if (grid[y][x] == '.') continue;
        for (int y1 = y+1; y1 < h; y1++) {
          for (int x1 = x+1; x1 < w; x1++) {
            if (grid[y1][x1] == '.') continue;
            int x2 = x - (y1-y),  y2 = y + (x1-x);
            int x3 = x2 + (x1-x), y3 = y2 + (y1-y);
            if (x2 < 0 or y2 < 0 or x2 >= w or y2 >= h) continue;
            if (x3 < 0 or y3 < 0 or x3 >= w or y3 >= h) continue;
            res += grid[y2][x2] == '#' and 
                   grid[y3][x3] == '#';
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
