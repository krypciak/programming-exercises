#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using pt = pair<int, int>;

bool has(const vector<char> &v, char c) {
  return find(v.begin(), v.end(), c) != v.end();
}

const vector<char> all{'#', '.', '|', '-', 'F', '7', 'L', 'J'};

//                                   has a pipe
const vector<char> fud{'|', 'L', 'J', '.'}; // up
const vector<char> fdd{'|', 'F', '7', '.'}; // down
const vector<char> frd{'-', 'F', 'L', '.'}; // right 
const vector<char> fld{'-', 'J', '7', '.'}; // left

const vector<char> backUd{'#', '-', 'L', 'J', '.'};
const vector<char> backDd{'#', '-', 'F', '7', '.'};
const vector<char> backLd{'#', '|', 'J', '7', '.'};
const vector<char> backRd{'#', '|', 'F', 'L', '.'};

unordered_map<char, pair<pt, pt>> charToDirs{
  {'|', {{0,  1}, {0, -1}}},
  {'-', {{1,  0}, {-1, 0}}},
  {'F', {{1,  0}, {0, 1}}},
  {'7', {{-1, 0}, {0, 1}}},
  {'L', {{1,  0}, {0, -1}}},
  {'J', {{-1, 0}, {0, -1}}},
};

using vc = vector<char>;
using mvc = unordered_map<char, vc>;
using mmvc = unordered_map<char, mvc>;
using mmmvc = unordered_map<char, mmvc>;
using mmmmvc = unordered_map<char, mmmvc>;

mmmmvc genAllPossibilitiesTable() {
  mmmmvc table;
  for (char u : all) for (char d : all) for (char l : all) for (char r : all) {
    vector<char> &arr = table[u][d][l][r];
    if (has(fud, d) and has(fld, r) and has(backUd, u) and has(backLd, l)) arr.push_back('F');
    if (has(fud, d) and has(frd, l) and has(backUd, u) and has(backRd, r)) arr.push_back('7');
    if (has(fdd, u) and has(fld, r) and has(backDd, d) and has(backLd, l)) arr.push_back('L');
    if (has(fdd, u) and has(frd, l) and has(backDd, d) and has(backRd, r)) arr.push_back('J');
    if (has(fdd, u) and has(fud, d) and has(backLd, l) and has(backRd, r)) arr.push_back('|');
    if (has(frd, l) and has(fld, r) and has(backUd, u) and has(backDd, d)) arr.push_back('-');
  }
  return table;
}

vc getPossibilitiesForGridPos(vector<string> &grid, mmmmvc &table, int x, int y) {
  char u = grid[y-1][x];
  char d = grid[y+1][x];
  char l = grid[y][x-1];
  char r = grid[y][x+1];
  return table[u][d][l][r];
}

array<pt, 4> offsets(int x, int y) {
 return {pt{x+1, y}, {x-1, y}, {x, y+1}, {x, y-1}};
}

array<pt, 2> charDirs(int x, int y, char c) {
  assert(c != '.');
  assert(c != '#');
  auto [a, b] = charToDirs[c];
  auto [xa1, ya1] = a;
  auto [xa2, ya2] = b;
  return {pt
    {x+xa1, y+ya1},
    {x+xa2, y+ya2},
  };
}

ll hashGrid(const vector<string> &grid, int w, int h) {
  vector<int> charCosts(256);
  charCosts['|'] = 2;
  charCosts['-'] = 3;
  charCosts['F'] = 5;
  charCosts['7'] = 7;
  charCosts['L'] = 11;
  charCosts['J'] = 13;
  ll costTotal = 0;
  for (int y = 1; y <= h; y++) {
    for (int x = 1; x <= w; x++) {
      char c = grid[y][x];
      costTotal += charCosts[c] * (y + (x-1)*1000);
    }
  }
  return costTotal;
}

struct FindAndUnion {
  vector<int> rep;
  vector<int> nodeCount;

  FindAndUnion(int n) {
    rep.resize(n);
    nodeCount.assign(n, 1);
    for (int i = 0; i < n; i++) rep[i] = i;
  }

  int find(int v) {
    if (rep[v] == v) return v;
    return rep[v] = find(rep[v]);
  }

  void unio(int v, int u) {
    v = find(v);
    u = find(u);
    if (v == u) return;
    if (nodeCount[v] > nodeCount[u]) swap(v, u);
    rep[v] = u;
    nodeCount[u] += nodeCount[v];
  }
};

class GridFindAndUnion {
  FindAndUnion fnu;
  int w, h;

public:
  GridFindAndUnion(int w, int h) : fnu(w*h), w(w), h(h) { }

  int find(int x, int y) {
    return fnu.find(x+y*w);
  }

  void unio(int x1, int y1, int x2, int y2) {
    fnu.unio(x1+y1*w, x2+y2*w);
  }
};

bool fillRemainingGaps(vector<string> &grid, int w, int h, mmmmvc &table) {
  function<bool(set<pt>)> dfs = [&](set<pt> tilesLeft) -> bool {
    while (true) {
      vector<pt> toRemove;
      for (auto [x, y] : tilesLeft) {
        const vc &pos = getPossibilitiesForGridPos(grid, table, x, y);
        if (pos.empty()) return false;
        if (pos.size() == 1) { 
          grid[y][x] = pos[0];
          toRemove.push_back({x, y});
        }
      }
      if (toRemove.empty()) break;
      for (const pt &pos : toRemove) tilesLeft.erase(pos);
    }

    // MRV: pick the unfilled cell with the fewest candidates.
    tuple<int, int, int> best{8, -1, -1};
    for (auto [x, y] : tilesLeft) {
      int sz = getPossibilitiesForGridPos(grid, table, x, y).size();
      best = min(best, {sz, x, y});
    }
    auto [_, bx, by] = best;

    // Leaf: verify single closed loop.
    if (bx == -1) {
      GridFindAndUnion fnu(w + 2, h + 2);
      int fx0 = -1, fy0 = -1;
      for (int y = 1; y <= h; y++) {
        for (int x = 1; x <= w; x++) {
          char c = grid[y][x];
          if (c == '#' || c == '.') continue;
          if (fx0 == -1) { fx0 = x; fy0 = y; }
          for (auto [nx, ny] : charDirs(x, y, c)) {
            char nc = grid[ny][nx];
            if (nc == '#' || nc == '.') return false;
            bool back = false;
            for (auto [mx, my] : charDirs(nx, ny, nc))
              if (mx == x && my == y) { back = true; break; }
            if (!back) return false;
            fnu.unio(x, y, nx, ny);
          }
        }
      }
      if (fx0 == -1) return false;
      for (int y = 1; y <= h; y++)
        for (int x = 1; x <= w; x++)
          if (grid[y][x] != '#' && grid[y][x] != '.' &&
              fnu.find(x, y) != fnu.find(fx0, fy0))
            return false;
      return true;
    }

    auto saved = grid;
    for (char c : getPossibilitiesForGridPos(grid, table, bx, by)) {
      grid[by][bx] = c;
      if (dfs(tilesLeft)) return true;
      grid = saved;
    }
    return false;
  };

  set<pt> tilesLeft;
  for (int y = 1; y <= h; y++) {
    for (int x = 1; x <= w; x++) {
      if (grid[y][x] != '.') continue;
      tilesLeft.insert({x, y});
    }
  }
  return dfs(tilesLeft);
}

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  vector<string> grid;
  string str;
  while (cin >> str) {
    if (grid.size() == 0) grid.push_back(string(str.size()+2, '#'));
    grid.push_back('#' + str + '#');
  }
  int h = (int)grid.size()-1;
  int w = (int)grid[0].size()-2;
  grid.push_back(string(w+2, '#'));

  GridFindAndUnion fnu(w+2, h+2);

  auto updateFnuOn = [&](int x, int y) {
    char c = grid[y][x];
    for (auto [nx, ny] : charDirs(x, y, c)) {
      char nc = grid[ny][nx];
      assert(nc != '#');
      if (nc == '.') continue;
      fnu.unio(x, y, nx, ny);
    }
  };

  auto place = [&](int x, int y, char c) {
    assert(grid[y][x] == '.');
    grid[y][x] = c;
    if (isPart2) updateFnuOn(x, y);
  };

  auto table = genAllPossibilitiesTable();

  vector<pt> toVisit{
    {1, 1},
    {w, 1},
    {1, h},
    {w, h}
  };
  vector<vector<bool>> inToVisit(h+2, vector<bool>(w+2));

  auto pushCell = [&](int x, int y) {
    char c = grid[y][x];
    if (c != '.') return;
    if (inToVisit[y][x]) return;
    inToVisit[y][x] = true;
    toVisit.push_back({x, y});
  };

  auto pushNeigh = [&](int x, int y) {
    for (auto [nx, ny] : offsets(x, y)) pushCell(nx, ny);
  };

  int gaps = 0;
  for (int y = 1; y <= h; y++) {
    for (int x = 1; x <= w; x++) {
      if (grid[y][x] == '.') gaps++;
      else if (isPart2 and grid[y][x] != '#') updateFnuOn(x, y);
    }
  }

  auto isInvalidDueToFutureSameLoop = [&](char c, int x, int y, int fx, int fy) {
    int rep = fnu.find(fx, fy);

    int dx = fx-x;
    int dy = fy-y;
    bool vertical = dx == 0;
    bool horizontal = !vertical;


    // bool - check for vertical/horizontal (depends on bool) (before rotation) pipe
    vector<tuple<char, int, int>> poses;
    if (c == '|' or c == '-') {
      poses.push_back({c == '|' ? (dy == 1 ? 'd' : 'u') : (dx == 1 ? 'r' : 'l'), x-2*dx, y-2*dy});
    } else if (c == 'F' or c == 'L') {
      poses.push_back({c == 'F' ? (vertical ? 'u' : 'l') : (vertical ? 'd' : 'l'), fx + vertical, fy + (c == 'F' ? 1 : -1)*horizontal});
      poses.push_back({c == 'F' ? (vertical ? 'l' : 'u') : (vertical ? 'l' : 'd'), x + 2*vertical, y + (c == 'F' ? 1 : -1)*horizontal*2});
    } else if (c == 'J' or c == '7') {
      poses.push_back({c == 'J' ? (vertical ? 'd' : 'r') : (vertical ? 'u' : 'r'), fx - vertical, fy + (c == '7' ? 1 : -1)*horizontal});
      poses.push_back({c == 'J' ? (vertical ? 'r' : 'd') : (vertical ? 'r' : 'u'), x - 2*vertical, y + (c == '7' ? 1 : -1)*horizontal*2});
    }
    for (auto [type, nx, ny] : poses) {
      if (nx < 0 or nx > w or ny < 0 or ny > h) continue;
      char nc = grid[ny][nx];
      if (nc == '.' or nc == '#') continue;
      int nrep = fnu.find(nx, ny);
      if (rep != nrep) continue;

      bool isBlocking;
      if (type == 'u')      isBlocking = has(fud, nc);
      else if (type == 'd') isBlocking = has(fdd, nc);
      else if (type == 'l') isBlocking = has(fld, nc);
      else if (type == 'r') isBlocking = has(frd, nc);
      else assert(false);

      if (isBlocking) return true;
    }
    return false;
  };

  auto checkAndGetOnlyValidCharConsideringFuture = [&](int x, int y, const vc &posChars) -> char {
    char lastValid = 0;
    for (char c : posChars) {
      for (auto [fx, fy] : charDirs(x, y, c)) {
        if (grid[fy][fx] == '.') continue;
        if (isInvalidDueToFutureSameLoop(c, x, y, fx, fy)) continue;
        else {
          if (lastValid) return 0;
          lastValid = c;
        }
      }
    }
    return lastValid;
  };

  int lastGaps;
  do {
    lastGaps = gaps;
    for (int y = 1; y <= h; y++) {
      for (int x = 1; x <= w; x++) {
        if (grid[y][x] != '.') pushNeigh(x, y);
      }
    }

    while (!toVisit.empty()) {
      vector<pt> toVisitCopy = move(toVisit);
      toVisit = {};
      for (auto [x, y] : toVisitCopy) {
        inToVisit[y][x] = false;
        if (grid[y][x] != '.') continue;
        char nc = 0;
        const vc posChars = getPossibilitiesForGridPos(grid, table, x, y);
        if (posChars.size() == 1) {
          nc = posChars[0];
        } else if (isPart2 and posChars.size() >= 2) {
          nc = checkAndGetOnlyValidCharConsideringFuture(x, y, posChars);
        }
        if (nc) {
          place(x, y, nc);
          pushNeigh(x, y);
          gaps--;
          // println("placing {} at {}, {}", nc, x, y);
          // for (string s : grid) println("{}", s);
        }
      }
    }
    // println("lastGaps: {}, gaps: {}", lastGaps, gaps);
  } while (isPart2 and lastGaps > gaps);

  if (isPart2) {
    // println("remaining gaps: {}", gaps);
    fillRemainingGaps(grid, w, h, table);
  }

  if (isPart2) {
    auto countGaps = [&]() {
      int gaps = 0;
      for (int y = 1; y <= h; y++) {
        for (int x = 1; x <= w; x++) {
          if (grid[y][x] == '.') gaps++;
        }
      }
      return gaps;
    };

    int gaps = countGaps();
    if (gaps) {
      for (string s : grid) println("{}", s);
      println("gaps: {}", gaps);
    }
  }

  cout << hashGrid(grid, w, h) << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout, true); }
#else
#include "../../../tester.h"
int main() {
  test("part1ex", true, false);
  test("part1ex2", true, false);
  test("part1ex3", true, false);
  test("part1", true, false);
  test("part2ex", true, true);
  test("part2ex2", true, true);
  test("part2ex3", true, true);
  test("part2", true, true);
  return 0;
}
#endif
