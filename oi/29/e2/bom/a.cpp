#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int n;
  cin >> n;
  int sx, sy, ex, ey;

  vector<vector<char>> board(n+2, vector<char>(n+2, 'X'));
  for (int y = 1; y <= n; y++) for (int x = 1; x <= n; x++) {
    char &v = board[y][x];
    cin >> v;
    if (v == 'P') sx = x, sy = y;
    else if (v == 'K') ex = x, ey = y;
  }


  using tp = tuple<int, int, int>;
  tp res = {-1, -1, -1};
  int d;

  vector<vector<vector<int>>> dists(6, vector<vector<int>>(n+2, vector<int>(n+2, INT_MAX)));
  vector<vector<vector<tp>>> backtrace(6, vector<vector<tp>>(n+2, vector<tp>(n+2, {-1, -1, -1})));
  vector<tp> toVisit{{sx, sy, 0}};
  dists[0][sy][sx] = 0;
  for (d = 1; !toVisit.empty(); d++) {
    vector<tp> nextToVisit;
    for (auto [x, y, t] : toVisit) {
      if (x == ex && y == ey) {
        nextToVisit.clear();
        res = {x, y, t};
        break;
      }

      vector<pair<int, int>> allowedMoves;
           if (t == 0 || t == 5) allowedMoves = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
      else if (t == 1 || t == 4) allowedMoves = {{1, 0}, {-1, 0}};
      else if (t == 2 || t == 3) allowedMoves = {                 {0, 1}, {0, -1}};

      for (auto [ax, ay] : allowedMoves) {
        int nx = x+ax;
        int ny = y+ay;
        char v = board[ny][nx];
        if (v == 'X') continue;

        auto push = [&](int nx, int ny, int nt) {
          if (dists[nt][ny][nx] != INT_MAX) return;
          dists[nt][ny][nx] = d;
          backtrace[nt][ny][nx] = {x, y, t};
          nextToVisit.push_back({nx, ny, nt});
        };

        if (t == 0) {
          if (v == '#') {
            push(nx, ny, 1);
            push(nx, ny, 3);
          } else push(nx, ny, 0);
        } else if (t == 1 || t == 3) {
          push(nx, ny, t+1);
          push(nx, ny, t);
        } else if (t == 2 || t == 4) {
          push(nx, ny, 5);
          push(nx, ny, t);
        } else if (t == 5) {
          if (v == '#') continue;
          push(nx, ny, 5);
        }
      }
    }
    toVisit = nextToVisit;
  }

  auto [x, y, t] = res;
  if (x == -1) {
    cout << "NIE" << '\n';
  } else {
    d -= 2;
    cout << d << '\n';

    vector<char> bt;

    int bx = sx;
    int by = sy;
    if (t == 1 || t == 3) {
      bx = ex;
      by = ey;
    }
    while (x != sx || y != sy) {
      auto [px, py, pt] = backtrace[t][y][x];
      char letter = x == px ? py>y ? 'G' : 'D' 
                            : px>x ? 'L' : 'P';
      bt.push_back(letter);

      // println("from t: {} -> {}, x: {} -> {}, y: {} -> {}", t, pt, x, px, y, py);
      if ((t == 2 && pt == 1) || (t == 4 && pt == 3)) {
        bx = x;
        by = y;
      }

      x = px;
      y = py;
      t = pt;
    }

    cout << by << ' ' << bx << '\n';
    // println("dist: {}, {}", d, bt);
    assert((int)bt.size() == d);
    for (int i = d-1; i >= 0; i--) cout << bt[i];
    cout << '\n';
  }
  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../../tester.h"
int main() {
  test("ex0");
  test("ex1");
  test("ex2");
  return 0;
}
#endif
