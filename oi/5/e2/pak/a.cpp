#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using pt = pair<int, int>;

ll solve(istream &cin) {
  int n;
  cin >> n;

  const int MAX_R = 10'000+1;
  vector<vector<ll>> pud(MAX_R);
  for (int i = 0; i < n; i++) {
    int r, v;
    cin >> r >> v;
    pud[r].push_back(v);
  }
  for (int i = 0; i < MAX_R; i++) sort(pud[i].begin(), pud[i].end());

  int q;
  cin >> q;
  vector<pair<int, int>> kon(q);
  for (int i = 0; i < q; i++) {
    int r, c;
    cin >> r >> c;
    kon[i] = {r, c};
  }

  sort(kon.begin(), kon.end());


  int curR = 0;
  vector<ll> curRPud = pud[0];
  int curRPudUsed = 0;

  ll totalCost = 0;
  for (int konI = 0; konI < q; konI++) {
    auto [konR, konC] = kon[konI];

    for (; curR < konR; curR++) {
      vector<ll> oldRPud = curRPud;
      curRPud = pud[curR+1];
      for (int i = curRPudUsed; i+1 < (int)oldRPud.size(); i += 2) {
        ll av = oldRPud[i];
        ll bv = oldRPud[i+1];
        ll nv = av + bv;
        curRPud.push_back(nv);
      }
      sort(curRPud.begin(), curRPud.end());

      curRPudUsed = 0;
    }

    if ((int)curRPud.size() < konC) return -1;
    for (int i = 0; i < konC; i++) {
      totalCost += curRPud[i];
    }
    curRPudUsed = konC;
  }

  return totalCost;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  ll res = solve(cin);
  if (res == -1) cout << "NIE" << '\n';
  else cout << res << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../../tester.h"
int main() {
  test("ex1");
  test("ex0");
  return 0;
}
#endif
