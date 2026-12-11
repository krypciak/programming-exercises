#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

struct Cond {
  ll val;
  bool less;

  bool eval(ll acc) const {
    if (less) return acc < val;
    else return acc > val;
  }

  string toString() const {
    return format("acc {} {}", less ? '<' : '>', val);
  }
};

struct Eq {
  bool varSign;
  ll val;
  optional<Cond> cond;

  ll eval(ll acc) const {
    if (cond and !cond->eval(acc)) return acc;

    if (!varSign) acc = -acc;
    return acc + val;
  }

  ll evalBackwardsUnconditional(ll acc) const {
    ll x = acc - val;
    if (!varSign) x = -x;
    return x;
  }

  string toString() const {
    return format("acc <- {}acc + {}{}", varSign ? '+' : '-', val, cond ? format(" if {}", cond->toString()) : "");
  }
};

const ll TARGET = 2026;
ll part1(const vector<Eq> &eqs, ll acc) {
  for (const Eq &eq : eqs) {
    acc = eq.eval(acc);
  }
  return acc;
}

struct Range {
  ll lo, hi;

  ll count() const {
    return hi - lo + 1;
  }

  bool operator<(const Range &a) const { return lo < a.lo; }
};
using RangeSet = vector<Range>;

RangeSet mergeRanges(RangeSet ranges) {
  if (ranges.empty()) return ranges;
  sort(ranges.begin(), ranges.end());

  RangeSet nr;
  nr.reserve(ranges.size());
  nr.push_back(ranges[0]);
  for (auto [lo, hi] : ranges) {
    Range &last = nr.back();
    if (lo > last.hi + 1) {
      nr.push_back({lo, hi});
    } else if (hi > last.hi) {
      last.hi = hi;
    }
  }
  return nr;
}

RangeSet offsetAndFlipRanges(const RangeSet &ranges, bool sign, ll offset) {
  RangeSet nr;
  nr.reserve(ranges.size());
  for (auto [lo, hi] : ranges) {
    if (sign) nr.push_back({lo + offset, hi + offset});
    else      nr.push_back({offset - hi, offset - lo});
  }
  return nr;
}

void filterRanges(const RangeSet &S, ll v, RangeSet &r, bool useHi) {
  for (auto [lo, hi] : S) { 
    if (useHi) hi = min(hi, v);
    else       lo = max(lo, v);
    if (lo <= hi) r.push_back({lo, hi});
  }
}

ll part2(const vector<Eq> &eqs) {
  RangeSet S{{TARGET, TARGET}};

  for (int i = (int)eqs.size() - 1; i >= 0; i--) {
    const Eq &eq = eqs[i];
    bool sign = eq.varSign;
    ll offset = sign ? -eq.val : eq.val;

    // println("{}/{} S size: {}", i, eqs.size(), S.size());

    RangeSet pre = mergeRanges(offsetAndFlipRanges(S, sign, offset));
    if (!eq.cond) {
      S = pre;
      continue;
    }

    auto [val, less] = *eq.cond;
    RangeSet newS;
    if (less) {
      filterRanges(pre, val-1, newS, true);
      filterRanges(S,   val, newS, false);
    } else {
      filterRanges(pre, val+1, newS, false);
      filterRanges(S,   val, newS, true);
    }
    S = mergeRanges(newS);
  }

  ll total = 0;
  for (const Range &r : S) total += r.count();
  return total;
}

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  vector<Eq> eqs;
  string line;
  while (getline(cin, line)) {
    istringstream l(line);

    string str;
    l >> str; assert(str == "acc");
    l >> str; assert(str == "=");

    ll val;
    l >> str;
    if (str[0] <= '9') val = stoll(str);
    else assert(str == "acc");

    l >> str;
    bool varSign = str == "+";

    l >> str;
    if (str[0] <= '9') {
      val = stoll(str);
      if (!varSign) { val = -val; varSign = true; }
    } else assert(str == "acc");

    optional<Cond> cond;
    if (l >> str) {
      assert(str == "if");

      l >> str; assert(str == "acc");

      l >> str;
      bool less = str == "<";

      l >> str;
      ll condll = stoll(str);

      cond = Cond{condll, less};
    }

    eqs.push_back({varSign, val, cond});
  }

  if (!isPart2) {
    cout << part1(eqs, TARGET) << '\n';
  } else {
    cout << part2(eqs) << '\n';
  }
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
