#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

int ng;
vector<vector<int>> g;
vector<int> depths;
vector<int> childCount;

int dfs(int v, int p, int d) {
  depths[v] = d;

  int count = 1;
  for (int c : g[v]) {
    if (depths[c] != -1) continue;
    count += dfs(c, v, d+1);
  }
  childCount[v] = count;
  return count;
}

int getCentroid(int v, int treeSize, int p = -1) {
  for (int c : g[v]) {
    if (c == p) continue;
    // if (removed[c]) continue;
    if (childCount[c]*2 > treeSize) 
      return getCentroid(c, treeSize, v);
  }
  return v;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int n;
  cin >> n;

  ng = n+1;
  g.assign(ng, {});
  for (int i = 0; i < n-1; i++) {
    int a, b;
    cin >> a >> b;
    g[a].push_back(b);
    g[b].push_back(a);
  }

  depths.assign(ng, -1);
  childCount.assign(ng, -1);
  dfs(1, 1, 0);

  cout << getCentroid(1, n);

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../tester.h"
int main() {
  test("ex0");
  return 0;
}
#endif
