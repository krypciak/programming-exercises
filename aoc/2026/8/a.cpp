#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

pair<ll, ll> calcPos(ll x, ll n) {
  if (x < n) return {0, x};
  ll i = (1+sqrt(1+8*(x-n)))/2;
  ll j = x-n-(i*(i-1))/2;
  return {i, j};
}

char charAtRecursive(ll x, ll n, const string &seed) {
  auto [i, j] = calcPos(x, n);
  if (i == 0) return seed[j];
  return charAtRecursive(2*(i-1)-j, n, seed);
}

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  string str; cin >> str;
  string seed; cin >> seed;
  cin >> str; cin >> str;
  ll ps; cin >> ps;
  cin >> str >> str;
  ll pl; cin >> pl;

  ps--;
  if (isPart2) ps += 100000000000000;

  ll n = (ll)seed.size();

  for (ll x = ps; x < ps+pl; x++) {
    cout << charAtRecursive(x, n, seed);
  }
  cout << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout, false); }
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
