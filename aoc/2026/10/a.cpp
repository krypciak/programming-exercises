#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using cord = short;
using pt = pair<cord, cord>;

array<pt, 4> offsets(cord x, cord y) {
 return {pt{x+1, y}, {x-1, y}, {x, y+1}, {x, y-1}};
}

static inline ull splitmix64(ull x) {
  x += 0x9e3779b97f4a7c15ULL;
  x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
  x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
  return x ^ (x >> 31);
}

ull hashRobots(const vector<pt>& robots, int w) {
  ull h = 0xcbf29ce484222325ULL;             // FNV offset basis
  for (const auto& [x, y] : robots) {
    ull v = (ull)y * (ull)w + (ull)x;
    h ^= splitmix64(v);
    h *= 0x100000001b3ULL;                       // FNV prime (order-dependent)
  }
  return h;
};

ll solveGrid(vector<string> &grid, bool isPart2) {
  cord w = grid[0].size();
  cord h = grid.size();
  const cord MAX_W = 128;
  const cord MAX_H = 128;
  assert(w < MAX_W);
  assert(h < MAX_H);

  vector<pt> robots;
  vector<pt> shelters;

  for (cord y = 1; y < h-1; y++) {
    for (cord x = 1; x < w-1; x++) {
      char c = grid[y][x];
      if (c == '@') robots.push_back({x, y});
      else if (c == 'S') shelters.push_back({x, y});
    }
  }

  auto bfs = [&](cord sx, cord sy) {
    vector<vector<short>> dists(h, vector<short>(w, SHRT_MAX));
    dists[sy][sx] = 0;
    vector<pt> toVisit{{sx, sy}};
    for (short d = 1; !toVisit.empty(); d++) {
      vector<pt> toVisitCopy = toVisit;
      toVisit = {};
      for (auto [x, y] : toVisitCopy) {
        for (auto [nx, ny] : offsets(x, y)) {
          if (dists[ny][nx] != SHRT_MAX) continue;
          char c = grid[ny][nx];
          if (c == '#') continue;
          dists[ny][nx] = d;
          toVisit.push_back({nx, ny});
        }
      }
    }
    return dists;
  };

  short rc = (cord)robots.size();
  assert(rc == (short)shelters.size());

  vector<vector<vector<short>>> shelterDists(rc);
  vector<pt> orderedShelters(rc);

  for (int s = 0; s < rc; s++) {
    auto [sx, sy] = shelters[s];
    vector<vector<short>> shelterDist = bfs(sx, sy);

    vector<int> reachableRobots;
    for (int r = 0; r < rc; r++) {
      auto [rx, ry] = robots[r];
      short dist = shelterDist[ry][rx];
      if (dist == SHRT_MAX) continue;
      reachableRobots.push_back(r);
    }
    assert(reachableRobots.size() == 1);

    int r = reachableRobots[0];
    shelterDists[r] = shelterDist;
    orderedShelters[r] = shelters[s];
  }

  if (!isPart2) {
    ll res = 0;
    for (int r = 0; r < rc; r++) {
      auto [rx, ry] = robots[r];
      res += shelterDists[r][ry][rx];
    }
    return res;
  } else {
    auto heur = [&](const vector<pt>& robots) {
      short mx = 0;
      for (int r = 0; r < rc; r++) {
        auto [x, y] = robots[r];
        mx = max(mx, shelterDists[r][y][x]);
      }
      return mx;
    };

    struct Entry {
      vector<pt> robots;
      int g;
      ull hash;
    };
    auto cmp = [&](const Entry& a, const Entry& b) {
      return a.g + heur(a.robots) > b.g + heur(b.robots);
    };
    priority_queue<Entry, vector<Entry>, decltype(cmp)> q(cmp);
    q.push({robots, 0, hashRobots(robots, w)});

    unordered_set<ull> closed;

    while (!q.empty()) {
      auto [robots, d, hash] = q.top();
      q.pop();

      if (!closed.insert(hash).second) continue;

      bool allReached = true;
      for (int r = 0; r < rc and allReached; r++) {
        auto [x, y] = robots[r];
        allReached = orderedShelters[r] == pt{x, y};
      }
      if (allReached) return d;

      for (auto [ax, ay] : offsets(0, 0)) {
        vector<pt> newRobots(rc);
        for (int r = 0; r < rc; r++) {
          auto [rx, ry] = robots[r];
          int nx = rx+ax;
          int ny = ry+ay;
          if (grid[ny][nx] == '#') nx = rx, ny = ry;
          newRobots[r] = {nx, ny};
        }
        ull hash = hashRobots(newRobots, w);
        if (closed.contains(hash)) continue;
        q.push({newRobots, d+1, hash});
      }
    }
    assert(false);
    return 0;
  }
}

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  vector<vector<string>> grids;
  string str;
  vector<string> grid;
  bool seenTop = false;
  while (cin >> str) {
    grid.push_back(str);

    bool isAllWall = true;
    for (char c : str) if (c != '#') { isAllWall = false; break; }

    if (isAllWall) {
      if (seenTop) {
        seenTop = false;
        grids.push_back(grid);
        grid = {};
      } else seenTop = true;
    }
  }

  ll res = 1;
  for (auto &grid : grids) {
    ll best = solveGrid(grid, isPart2);
    // println("best: {}", best);
    res *= best;
  }

  cout << res << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout, true); }
#else
#include "../../../tester.h"
int main() {
  // test("part1ex", true, false);
  // test("part1", true, false);
  test("part2ex", true, true);
  test("part2", true, true);
  return 0;
}
#endif
