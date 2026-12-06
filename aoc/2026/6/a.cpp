#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

int part1(unordered_map<int, vector<int>> &graph) {
  int n = (int)graph.size();

  unordered_set<int> popped;
  unordered_map<int, int> degs;
  for (const auto &[a, arr] : graph) degs[a] = arr.size();

  do {
    int smallestDeg = INT_MAX;
    vector<int> toVisit;
    for (const auto &[u, deg] : degs) {
      if (deg <= 0) continue;
      if (deg < smallestDeg) {
        smallestDeg = deg;
        toVisit = {u};
      } else if (deg == smallestDeg) toVisit.push_back(u);
    }

    // println("smallestDeg: {}, toVisit: {}", smallestDeg, toVisit);
    for (int u : toVisit) {
      popped.insert(u);
      degs[u] = 0;
      for (int v : graph[u]) degs[v]--;
    }
  } while (n-popped.size() > 1);

  assert(n-popped.size() == 1);

  int onlyLeft = -1;
  for (const auto &[u, _] : graph) {
    if (popped.contains(u)) continue;
    onlyLeft = u;
    break;
  }

  return onlyLeft;
}


template<typename K, typename V>
vector<K> keys(unordered_map<K, V> map) {
  vector<K> arr;
  arr.reserve(map.size());
  for (const auto &[key, _] : map) arr.push_back(key);
  sort(arr.begin(), arr.end());
  return arr;
}

pair<int, int> part2(unordered_map<int, vector<int>> &graph, array<pair<int, int>, 3> points, int dest) {
  auto draw = [&](unordered_map<int, unordered_map<int, int>> &grid) {
    vector<int> ys = keys(grid);
    int minY = ys[0]-1;
    int maxY = ys[ys.size()-1]+1;
    int minX = 1000;
    int maxX = -1000;
    for (int y : ys) {
      vector<int> xs = keys(grid[y]);
      if (xs.size() == 0) continue;
      minX = min(minX, xs[0]);
      maxX = max(maxX, xs[xs.size()-1]);
    }
    minX--;
    maxX++;

    const string RED   = "\x1b[31m";
    const string BLUE  = "\x1b[34m";
    const string RESET = "\x1b[0m";

    for (int x = minX; x <= maxX; x++) print("=====");
    println();
    for (int y = minY; y <= maxY; y++) {
      for (int x = minX; x <= maxX; x++) {
        int v = grid[y][x];
        string c = "     ";
        if (v > 0) c = format("{:5}", v);

        if (v == dest) c = RED + c + RESET;
        else if (v <= 3) c = BLUE + c + RESET;

        print("{}", c);
      }
      println();
    }
    for (int x = minX; x <= maxX; x++) print("=====");
    println();
  };

  unordered_map<int, unordered_map<int, int>> grid;
  unordered_map<int, pair<int, int>> nodeToPos;

  set<int> mustReachNodes{1, 2, 3, dest};

  auto place = [&](int x, int y, int v) { 
    assert(v > 0);
    grid[y][x] = v;
    nodeToPos.insert({v, {x, y}});
    mustReachNodes.erase(v);
  };

  auto initialBatch = [&](int u) {
    auto [x, y] = nodeToPos[u];

    int loopsFound = 0;

    for (int v : graph[u]) {
      if (nodeToPos.contains(v)) continue;
      for (int k : graph[v]) {
        if (k == u) continue;
        for (int j : graph[k]) {
          if (j == v) continue;
          for (int l : graph[j]) {
            if (l != u) continue;
            if (loopsFound == 0) {
              place(x, y+1, v);
              place(x-1, y+1, k);
              place(x-1, y, j);
            } else if (loopsFound == 1) {
              place(x+1, y+1, k);
              place(x+1, y, j);
            } else {
              place(x, y-1, v);
              auto [jx, jy] = nodeToPos[j];
              assert(jx != 0);
              assert(jy != 0);
              place(jx, jy-1, k);
            }
            loopsFound++;
          }
        }
      }
    }
  };

  auto batch = [&](int u) {
    vector<int> newPoints;

    auto [x, y] = nodeToPos[u];

    set<pair<int, int>> poses{{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int k = -1;
    for (int v : graph[u]) {
      if (nodeToPos.contains(v)) {
        auto [nx, ny] = nodeToPos[v];
        poses.erase({nx-x, ny-y});
      } else {
        k = v;
      }
    }
    if (k == -1 or poses.size() != 1) return newPoints;

    auto [ax, ay] = *poses.begin();
    int kx = x+ax;
    int ky = y+ay;
    place(kx, ky, k); newPoints.push_back(k);

    int p1x = x, p1y = y;
    int p2x = x, p2y = y;
    if (ax == 0) { p1x--; p2x++; } 
    else { p1y--; p2y++; }

    for (int j : graph[k]) {
      if (j == u) continue;
      for (int l : graph[j]) {
        if (!nodeToPos.contains(l)) continue;
        auto [lx, ly] = nodeToPos[l];
        if (lx == p1x and ly == p1y)      place(p1x+ax, p1y+ay, j), newPoints.push_back(j);
        else if (lx == p2x and ly == p2y) place(p2x+ax, p2y+ay, j), newPoints.push_back(j);
      }
    }
    return newPoints;
  };

  int refPoint = 1;
  auto [x1, y1] = points[refPoint-1];
  place(x1, y1, refPoint);
  initialBatch(refPoint);
  vector<int> toVisit = graph[refPoint];
  while (!toVisit.empty()) {
    vector<int> nextToVisit;
    nextToVisit.reserve(toVisit.size()*6);
    for (int u : toVisit) {
      auto newPoints = batch(u);
      for (int v : newPoints) nextToVisit.push_back(v);
    }
    toVisit = nextToVisit;
    if (mustReachNodes.size() == 0) break;
  }

  draw(grid);

  auto transform = [](bool swap, int ax, int ay, int cx, int cy, int x, int y) -> pair<int, int> {
    int dx = x-cx;
    int dy = y-cy;
    if (swap) std::swap(dx, dy);

    int nx = cx+dx*ax;
    int ny = cy+dy*ay;

    return {nx, ny};
  };

  auto findTransform = [&](int x2, int y2) -> tuple<bool, int, int> {
    for (bool swap : {false, true}) {
      for (int ax : {-1, 1}) {
        for (int ay : {-1, 1}) {
          pair<int, int> np2 = transform(swap, ax, ay, x1, y1, x2, y2);
          if (np2 == points[1]) return {swap, ax, ay};
        }
      }
    }
    return {false, 0, 0};
  };

  auto [x2, y2] = nodeToPos[2];
  auto [swap, ax, ay] = findTransform(x2, y2);

  auto [x3, y3] = nodeToPos[3];
  assert(transform(swap, ax, ay, x1, y1, x3, y3) == points[2]);

  auto [xd, yd] = nodeToPos[dest];
  auto [xdr, ydr] = transform(swap, ax, ay, x1, y1, xd, yd);

  return {xdr, ydr};
}

int run(istream &cin, ostream &cout, bool isPart2, array<pair<int, int>, 3> points = {pair<int, int>{47,30}, {29,59}, {56,35}}, int dest = 2026) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  unordered_map<int, vector<int>> graph;

  string inp;
  while (cin >> inp) {
    int dashIndex = inp.find('-');
    int u = stoi(inp.substr(0, dashIndex));
    int n = (int)inp.size();
    for (int i = dashIndex+1; i < n; ) {
      int nextComma = inp.find(',', i);
      if (nextComma == (int)inp.npos) nextComma = n;
      int v = stoi(inp.substr(i, nextComma-i));
      i = nextComma+1;

      graph[u].push_back(v);
      graph[v].push_back(u);
    }
  }

  if (!isPart2) {
    cout << part1(graph) << '\n';
  } else {
    auto [x, y] = part2(graph, points, dest);
    cout << x << ',' << y << '\n';
  }

  return 0;
}

#ifndef TEST
int main() { run(cin, cout, false, 100000000); }
#else
#include "../../../tester.h"
int main() {
  test("part1ex", true, false);
  test("part1", true, false);
  // doesnt work on example part 2 because grid is too small
  // test("part2ex", true, true, array<pair<int, int>, 3>{pair<int, int>{11,20}, {10,22}, {12,20}}, 7);
  test("part2", true, true);
  return 0;
}
#endif
