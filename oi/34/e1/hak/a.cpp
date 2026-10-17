#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

using Towers = vector<deque<int>>;

tuple<int, Towers, Towers> parseInput(istream &cin) {
  int k;
  cin >> k;

  Towers destT(k);
  for (int i = 0; i < k; i++) {
    int c;
    cin >> c;
    destT[i].assign(c, 0);
    for (int j = 0; j < c; j++) cin >> destT[i][j];
  }

  Towers towers(k);
  for (int i = 0; i < k; i++) {
    int c;
    cin >> c;
    towers[i].assign(c, 0);
    for (int j = 0; j < c; j++) cin >> towers[i][j];
  }

  return {k, towers, destT};
}


void printTowers(const Towers &towers) {
  // for (int i = 0; i < (int)towers.size(); i++) println("{}: {}", i, towers[i]);
};

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  auto [k, towers, destT] = parseInput(cin);


  printTowers(towers);

  vector<pair<int, int>> moves;
  for (int i = 1; i < k; i++) {
    for (int j = 0; j < (int)towers[i].size(); j++) {
      towers[0].push_back(towers[i][j]);
      moves.push_back({i, 0});
    }
    towers[i].clear();
  }

  printTowers(towers);

  int n = towers[0].size();
  vector<int> numToI(n+1, -1);
  for (int i = 0; i < n; i++) numToI[towers[0][i]] = i;

  vector<int> order(n);
  vector<int> orderToDestI(n);
  for (int i = 0, counter = 0; i < k; i++) {
    for (int j = 0; j < (int)destT[i].size(); j++) {
      orderToDestI[counter] = i;
      order[numToI[destT[i][j]]] = counter++;
    }
  }

  deque<pair<int, int>> left;
  deque<pair<int, int>> right;

  for (int i = 0; i < n; i++) left.push_back({order[i], towers[0][i]});

  const int RADIX_BIT_COUNT = 17;
  for (int bitI = 0; bitI <= RADIX_BIT_COUNT; bitI++) {
    int mask = 1 << bitI;
    for (int processed = 0; processed < n; processed++) {
      auto x = left.front();
      left.pop_front();
      if (x.first & mask) {
        moves.push_back({0, 1});
        right.push_back(x);
      } else {
        moves.push_back({0, 0});
        left.push_back(x);
      }
    }
    while (!right.empty()) {
      left.push_back(right.front());
      moves.push_back({1, 0});
      right.pop_front();
    };
  }

  towers[0].clear();
  for (auto [_, x] : left) towers[0].push_back(x); 
  printTowers(towers);

  // println("left: {}", left);
  // println("right: {}", right);

  while (left.size() != destT[0].size()) {
    auto [oi, x] = left.front();
    int i = orderToDestI[oi];
    left.pop_front();
    towers[0].pop_front();
    if (i == 0) {
      left.push_back({i, x});
    }
    towers[i].push_back(x);
    moves.push_back({0, i});
  }

  printTowers(towers);


  cout << moves.size() << '\n';
  for (auto [a, b] : moves) cout << a+1 << ' ' << b+1 << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#define TEST_OK
bool isTestOk(string inpS, string expS, string outS) {
  if (expS.size()) {}

  stringstream inp(inpS);
  auto [k, towers, destT] = parseInput(inp);

  stringstream out(outS);
  int movesCount;
  out >> movesCount;

  if (movesCount > 4'000'000) return false;

  while (movesCount--) {
    // printTowers(towers);
    int a, b;
    out >> a >> b;
    a--, b--;
    if (towers[a].empty()) {
      return false;
    }
    int x = towers[a].front();
    towers[a].pop_front();
    towers[b].push_back(x);
  }

  return destT == towers;
}
#include "../../../../tester.h"
int main() {
  test("hak0a");
  test("hak0b");
  test("hak0c");
  test("hak0d");
  test("hak0e");

  for (int i = 0; i < 1000; i++) test(format("net/tiny/{}", i), i % 500 == 0);
  for (int i = 0; i < 1000; i++) test(format("net/small/{}", i), i % 500 == 0);
  for (int i = 0; i < 1000; i++) test(format("net/medium/{}", i), i % 500 == 0);
  for (int i = 0; i < 100; i++) test(format("net/big/{}", i), i % 25 == 0);
  return 0;
}
#endif
