#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  vector<int> charToV(127);
  charToV['r'] = 0;
  charToV['o'] = 1;
  charToV['y'] = 2;
  charToV['g'] = 3;
  charToV['b'] = 4;
  charToV['v'] = 5;

  string str;
  cin >> str;

  ll res = 0;
  if (!isPart2) {
    int curr = 0;
    for (char c : str) {
      int v = charToV[c];
      int cost = 6-curr+v;
      if (cost > 6) cost -= 6;
      res += cost;
      curr = v;
    }
  } else {
    vector<int> counts(6);
    for (char c : str) counts[charToV[c]]++;

    int curr = 0;
    res += counts[0]*6;

    for (int v = 5; v >= 1; v--) {
      if (counts[v] == 0) continue;
      int initialJumpPenalty = curr-v;
      if (initialJumpPenalty < 0) initialJumpPenalty += 6;
      res += counts[v]*6 - initialJumpPenalty;
      curr = v;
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
  test("part2", true, true);
  return 0;
}
#endif
