#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll toOctal(ll v) {
  ll res = 0;
  ll pow = 1;
  while (v > 0) {
    res += (v&0x7) * pow;
    v >>= 3;
    pow *= 10;
  }
  return res;
}

ll replaceNumDigits(ll v, int a, int b) {
  if (v == 0 && a == 0) return b;
  ll nv = 0;
  ll pow = 1;
  while (v > 0) {
    int d = v%10;
    v /= 10;
    if (d == a) d = b;
    nv += d * pow;
    pow *= 10;
  }
  return nv;
}

enum OpeType { Mul, Div, Oct, Bksp, Rep, Num };

struct Ope {
  OpeType type;
  ll a;
  ll b;

  Ope(string seq) {
    seq = seq.substr(1, seq.length()-2);

    if (seq[0] == '*') {
      type = OpeType::Mul;
      seq = seq.substr(1);
      a = stoll(seq);
    } else if (seq[0] == '/') {
      type = OpeType::Div;
      seq = seq.substr(1);
      a = stoll(seq);
    } else if (seq == "oct") {
      type = OpeType::Oct;
    } else if (seq == "bksp") {
      type = OpeType::Bksp;
    } else if (seq.contains('>')) {
      type = OpeType::Rep;
      auto pos = seq.find("->");
      a = stoll(seq.substr(0, pos));
      b = stoll(seq.substr(pos + 2));
    } else {
      type = OpeType::Num;
      a = stoll(seq);
    }
  }

  ll apply(ll v) const {
    if (type == OpeType::Mul) return v * a;
    if (type == OpeType::Div) return v / a;
    if (type == OpeType::Oct) return toOctal(v);
    if (type == OpeType::Bksp) return v / 10;
    if (type == OpeType::Rep) return replaceNumDigits(v, a, b);
    return v*10 + a;
  }
};

int run(istream &cin, ostream &cout, bool isPart2, ll part2maxDisplayNum = 10000) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  vector<Ope> opes;
  string seq;
  while (cin >> seq) opes.push_back(Ope(seq));

  const int maxDepth = !isPart2 ? 3 : INT_MAX;

  unordered_set<ll> reachable;
  reachable.insert(0);
  vector<ll> toVisit{0};
  for (int d = 1; !toVisit.empty() and d <= maxDepth; d++) {
    vector<ll> nextToVisit;
    nextToVisit.reserve(toVisit.size()*opes.size());
    for (ll v : toVisit) {
      for (const Ope &ope : opes) {
        ll nv = ope.apply(v);
        if (isPart2 && nv >= part2maxDisplayNum) continue;
        if (reachable.contains(nv)) continue;
        reachable.insert(nv);
        nextToVisit.push_back(nv);
      }
    }
    toVisit = nextToVisit;
  }

  ll res = 0;
  for (ll v : reachable) res += v;

  cout << res << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout, false, 100000000); }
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
