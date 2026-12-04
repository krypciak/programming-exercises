#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll solveSeq(string seq) {
  vector<vector<int>> charPos(127);
  int n = (int)seq.size();
  for (int i = 0; i < n; i++) {
    char c = seq[i];
    if (c == '?') continue;
    charPos[c].push_back(i);
  }
  vector<char> charUsed;
  for (int c = 1; c < 127; c++) if (charPos[c].size() > 0) charUsed.push_back(c);

  if (charUsed.size() <= 1) return 1;

  auto checkMod = [&](int mod) {
    vector<char> taken(mod, 0);
    for (char c : charUsed) {
      for (int i : charPos[c]) {
        int imod = i % mod;
        if (taken[imod] and taken[imod] != c) return false;
        taken[imod] = c;
      }
    }
    return true;
  };

  for (int mod = 1; mod < n; mod++) {
    if (checkMod(mod)) return mod;
  }
  return n;
}

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  ll res = 0;

  string seq;
  if (!isPart2) {
    while (cin >> seq) res += solveSeq(seq);
  } else {
    string tmp;
    while (cin >> tmp) seq += tmp;
    res = solveSeq(seq);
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
  test("part2", true, true);
  return 0;
}
#endif
