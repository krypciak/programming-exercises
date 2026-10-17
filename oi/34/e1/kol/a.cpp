#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Inst {
  int m, n, e, s, w;
  char dir;
};

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);


  int k, t;
  cin >> k >> t;

  const int n = 2001;
  vector<vector<int>> colors(n, vector<int>(n, 0));

  for (int y = 0; y < n/2; y++) {
    for (int x = 0; x < n; x++) colors[y][x] = 2;
  }
  for (int y = n/2+1; y < n; y++) {
    for (int x = 0; x < n; x++) colors[y][x] = 1;
  }

  int y = n/2;
  for (int x = 0; x < n/2; x++) colors[y][x] = 1;

  for (int x = n/2; x < n; x++) colors[y][x] = x % 3 == 0 ? 2 : 1;


  for (int y = 0; y < n; y++) {
    for (int x = 0; x < n; x++) cout << colors[y][x] << ' ';
    cout << '\n';
  }

  vector<Inst> insts;
  insts.push_back({2, 2, 2, 1, 2, 'S'});
  insts.push_back({2, 2, 2, 2, 2, 'S'});

  insts.push_back({1, 1, 1, 1, 1, 'N'});

  insts.push_back({1, 2, 1, 1, 2, 'W'});
  insts.push_back({2, 2, 1, 1, 1, 'W'});
  insts.push_back({1, 2, 2, 1, 1, 'W'});

  insts.push_back({1, 2, 1, 1, 1, 'E'});

  cout << insts.size() << '\n';
  for (auto [m, n, e, s, w, dir] : insts) {
    cout << m << ' ' << n << ' ' << e << ' ' << s << ' ' << w << ' ' << dir << '\n';
  }

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../../tester.h"
int main() {
  test("ex0");
  return 0;
}
#endif
