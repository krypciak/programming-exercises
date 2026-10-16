#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

vector<ll> getDivisors(ll x, ll maxNum) {
  vector<ll> arr;
  vector<ll> biggerArr;
  for (ll i = 1; i <= sqrt(x); i++) {
    if (x % i == 0) {
      if (i >= maxNum) arr.push_back(i);
      if (i != x/i and x/i >= maxNum) biggerArr.push_back(x/i);
    }
  }
  arr.insert(arr.end(), biggerArr.rbegin(), biggerArr.rend());
  return arr;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int n;
  cin >> n;

  vector<int> arr(n);
  for (int i = 0; i < n; i++) cin >> arr[i];

  vector<ll> ps(n+1);
  for (int i = 1; i <= n; i++) ps[i] = ps[i-1] + arr[i-1];

  ll allSum = ps[n];

  ll maxNum = 1;
  for (ll x : arr) maxNum = max(maxNum, x);

  vector<ll> divisors = getDivisors(allSum, maxNum);

  int maxRes = 0;
  for (ll t : divisors) {
    int found = 0;

    ll targetUpperBound = allSum / t;
    if (maxRes >= targetUpperBound) continue;

    for (int i = 0; i < n; i++) {
      ll currSum = ps[i];
      ll lookingFor = currSum + t;
      auto res = lower_bound(ps.begin()+i, ps.end(), lookingFor);
      if (res == ps.end() || *res != lookingFor) { found = 0; break; }
      i = distance(ps.begin(), res)-1;
      found++;
    }
    maxRes = max(maxRes, found);
  }

  cout << maxRes << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../../tester.h"
int main() {
  test("ex0");
  test("ex1");

  // for (int i = 1; i <= 1000; i++) test(format("net/sto/{}", i), false);
  // for (int i = 1; i <= 1000; i++) test(format("net/dziesiec/{}", i), false);
  // for (int i = 1; i <= 1000; i++) test(format("net/dzisiectys/{}", i), false);
  // for (int i = 1; i <= 1000; i++) test(format("net/milion/{}", i), false);
  // for (int i = 1; i <= 1000; i++) test(format("net/stotys/{}", i), false);
  return 0;
}
#endif
