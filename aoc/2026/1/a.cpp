#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  vector<ll> nums;
  ll x;
  while (cin >> x) nums.push_back(x);

  unordered_map<ll, int> counts;
  for (ll x : nums) counts[x]++;

  vector<pair<int, ll>> highest;
  const int defValue = isPart2 ? INT_MAX : -1;
  highest.assign(3, {defValue, defValue});
  for (auto [x, count] : counts) {
    for (int i = (int)highest.size()-1; i >= 0; i--) {
      ll a = count;
      ll b = highest[i].first;
      if (isPart2 ? a < b : a > b) {
        for (int j = 0; j < i; j++) highest[j] = highest[j+1];
        highest[i] = {count, x};
        break;
      }
    }
  }

  ll res = highest[0].second * highest[1].second * highest[2].second;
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
