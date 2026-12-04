#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll solveSeq(const string &seq) {
  int n = (int)seq.size();
  vector<int> charPos;
  for (int i = 0; i < n; i++) {
    char c = seq[i];
    if (c == '?') continue;
    charPos.push_back(i);
  }

  auto checkMod = [&](int mod) {
    for (int i : charPos) {
      char c = seq[i];
      for (int j = i % mod; j < n; j += mod) {
        if (seq[j] != '?' and seq[j] != c) return false;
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
