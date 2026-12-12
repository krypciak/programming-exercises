#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using pt = pair<int, int>;

array<pt, 4> offsets(int x, int y) {
 return {pt{x, y-1}, {x+1, y}, {x, y+1}, {x-1, y}};
}

const ll MAX_DIST = 100000000000000000LL;
vector<vector<ll>> bfsGrid(const vector<string> grid, int sx, int sy, int w) {
  vector<vector<ll>> dists(w, vector<ll>(w, MAX_DIST));
  dists[sy][sx] = 0;
  vector<pt> toVisit{{sx, sy}};
  for (ll d = 1; !toVisit.empty(); d++) {
    auto toVisitCopy = toVisit;
    toVisit.clear();
    for (auto [x, y] : toVisitCopy) {
      for (auto [nx, ny] : offsets(x, y)) {
        if (nx < 0 or nx >= w or ny < 0 or ny >= w) continue;
        if (dists[ny][nx] != MAX_DIST) continue;
        if (grid[ny][nx] == '#') continue;
        dists[ny][nx] = d;
        toVisit.push_back({nx, ny});
      }
    }
  }
  return dists;
}

// floyd-warshall
vector<vector<ll>> distancesBetweenAllPointsInGraph(const vector<vector<ll>> &graph, int n) {
  vector<vector<ll>> dists = graph;
  for (int k = 0; k < n; k++) {
    for (int i = 0; i < n; i++) {
      if (dists[i][k] == MAX_DIST) continue;
      for (int j = 0; j < n; j++) {
        // if (dists[k][j] == MAX_DIST) continue;
        dists[i][j] = min(dists[i][j], dists[i][k]+dists[k][j]);
      }
    }
  }
  return dists;
};

ll calcUniqueNodeId(int w, int x, int y, int dir, ll pos) {
  x++;
  y++;
  if (dir == 0) { y--; dir = 2; }
  else if (dir == 3) { x--; dir = 1; }
  ll id = (x+y*(w+2)) + (dir << 10) + (pos << 12);
  return id;
}

ll getPosFromNodeId(ll id) {
  return id >> 12;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  unordered_map<char, vector<string>> recRooms;
  unordered_map<char, vector<string>> munRooms;

  string str;
  while (cin >> str) {
    assert(str == "Room");
    cin >> str; assert(str.size() == 4);
    char r = str[1];

    auto &rec = recRooms[r];
    while (cin >> str and str[0] != '#') 
      rec.push_back(str);

    int h = (int)rec.size();

    auto &mun = munRooms[r];
    mun.push_back(str);
    for (int y = 1; y < h; y++) {
      cin >> str;
      mun.push_back(str);
    }
  }

  const int MAX_W = 20;
  const char INITIAL_ROOM = 'T';
  int w = (int)recRooms[INITIAL_ROOM].size();
  assert((int)recRooms[INITIAL_ROOM][0].size() == w);
  assert(w % 2 == 1);
  assert(w < MAX_W);
  assert(MAX_W*MAX_W < 1024);

  array<pt, 4> inletPoses{pt
    {w/2, 0  },
    {w-1, w/2},
    {w/2, w-1},
    {0  , w/2},
  };
  for (const auto &[r, grid] : munRooms) {
    assert(grid[0  ][0  ] == '#');
    assert(grid[w-1][0  ] == '#');
    assert(grid[0  ][w-1] == '#');
    assert(grid[w-1][w-1] == '#');
    for (auto [x, y] : inletPoses) assert(grid[y][x] == '.');
  }

  //              dirs                pos interCons    dir  pos dist
  using CompMap = array<unordered_map<ll, vector<tuple<int, ll, ll>>>, 4>;
  //                                room  
  using RoomCompMap = unordered_map<char, CompMap>;
  auto createInitialRoomCompMap = [&]() {
    //            room  
    RoomCompMap rcm;
    for (const auto &[r, grid] : munRooms) {
      for (int from = 0; from < 4; from++) {
        auto [sx, sy] = inletPoses[from];
        auto dists = bfsGrid(grid, sx, sy, w);
        for (int to = 0; to < 4; to++) {
          if (from == to) continue;
          auto [dx, dy] = inletPoses[to];
          ll d = dists[dy][dx];
          if (d == MAX_DIST) continue;
          rcm[r][from][0].push_back({to, 0, d+1});
        }
      }
    }
    return rcm;
  };

  auto expand = [&](char toExpand, RoomCompMap &rcm) -> CompMap {
    int flatIdCounter = 0;
    unordered_map<ll, int> nodeUniqueIdToFlatId;
    unordered_map<int, tuple<int, int, int, ll>> flatIdToInfo;
    auto getFlatNodeId = [&](int x, int y, int dir, ll pos) {
      ll uid = calcUniqueNodeId(w, x, y, dir, pos);
      if (nodeUniqueIdToFlatId.contains(uid)) return nodeUniqueIdToFlatId[uid];
      int flatId = flatIdCounter++;
      nodeUniqueIdToFlatId[uid] = flatId;
      flatIdToInfo[flatId] = {x, y, dir, pos};
      return flatId;
    };

    const int maxNodeCount = 4*w*w;
    vector<vector<ll>> graph(maxNodeCount, vector<ll>(maxNodeCount, MAX_DIST));
    array<vector<int>, 4> outNodes;

    for (int y = 0; y < w; y++) {
      for (int x = 0; x < w; x++) {
        char r = recRooms[toExpand][y][x];

        const auto offsetsPoses = offsets(x, y);
        for (int dir = 0; dir < 4; dir++) {
          auto [nx, ny] = offsetsPoses[dir];
          bool isOutOfBounds = nx < 0 or nx >= w or ny < 0 or ny >= w;
          for (auto &[pos, interCons] : rcm[r][dir]) {
            int id = getFlatNodeId(x, y, dir, pos);
            if (isOutOfBounds) outNodes[dir].push_back(id);
            for (auto [ndir, npos, dist] : interCons) {
              int nid = getFlatNodeId(x, y, ndir, npos);
              graph[id][nid] = dist;
            }
          }
        }
      }
    }

    auto dists = distancesBetweenAllPointsInGraph(graph, flatIdCounter);
    CompMap nrcm;
    for (int fromDir = 0; fromDir < 4; fromDir++) {
      for (int fromId : outNodes[fromDir]) {
        for (int toDir = 0; toDir < 4; toDir++) {
          for (int toId : outNodes[toDir]) {
            if (fromId == toId) continue;
            ll dist = dists[fromId][toId];
            if (dist == MAX_DIST) continue;

            // println("connection between {} {} and {} {} with length: {}", fromDir, fromId, toDir, toId, dist);

            ll fromPos = get<3>(flatIdToInfo[fromId]);
            ll toPos   = get<3>(flatIdToInfo[toId]);

            nrcm[fromDir][fromPos].push_back({toDir, toPos, dist});
          }
        }
      }
    }

    return nrcm;
  };

  RoomCompMap lastRcm = createInitialRoomCompMap();
  for (int ei = 1; ei <= 8; ei++) {
    println("expansion {}", ei);
    RoomCompMap newRcm;
    for (auto [r, _] : recRooms) {
      auto cm = expand(r, lastRcm);
      newRcm[r] = cm;
      println("cm of {}: {}", r, cm);
    }
    lastRcm = newRcm;
  }
  CompMap cmT = expand(INITIAL_ROOM, lastRcm);
  println("final {} expansion: {}", INITIAL_ROOM, cmT);
  ll minDist = LLONG_MAX; 
  for (auto &[_, interCons] : cmT[1]) {
    for (auto [dir, _, dist] : interCons) {
      if (dir != 3) continue;
      minDist = min(minDist, dist);
    }
  }

  minDist--;
  cout << minDist << '\n';
  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../tester.h"
int main() {
  test("part1ex", true);
  test("part1", true);
  return 0;
}
#endif
