#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

int k;
int ng;
vector<vector<int>> g;
vector<int> subtreeSize;
vector<bool> removed;
vector<int> allDists;

ll answer;

int getSubtreeSize(int v, int p = -1) {
  int count = 1;
  for (int c : g[v]) {
    if (c == p or removed[c]) continue;
    count += getSubtreeSize(c, v);
  }
  subtreeSize[v] = count;
  return count;
}

int getCentroid(int v, int treeSize, int p = -1) {
  for (int c : g[v]) {
    if (c == p or removed[c]) continue;
    if (subtreeSize[c]*2 > treeSize) 
      return getCentroid(c, treeSize, v);
  }
  return v;
}

void getDistances(int v, int p, int d, vector<int> &dists) {
  if (d > k) return;
  dists.push_back(d);
  for (int c : g[v]) {
    if (c == p or removed[c]) continue;
    getDistances(c, v, d+1, dists);
  }
}

void processCentroid(int cent) {
  allDists[0] = 1;
  vector<int> touched;
  for (int c : g[cent]) {
    if (removed[c]) continue;

    vector<int> dists;
    getDistances(c, cent, 1, dists);

    for (int d : dists) {
      int i = k-d;
      if (i < 0) continue;
      answer += allDists[i];
    }

    for (int d : dists) {
      if (allDists[d] == 0) touched.push_back(d);
      allDists[d]++;
    }
  }
  for (int d : touched) allDists[d] = 0;
}

void decompose(int v) {
  int treeSize = getSubtreeSize(v);
  int cent = getCentroid(v, treeSize);

  processCentroid(cent);
  removed[cent] = true;

  for (int c : g[cent]) {
    if (removed[c]) continue;
    decompose(c);
  }
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int n;
  cin >> n >> k;

  ng = n+1;
  g.assign(ng, {});
  for (int i = 0; i < n-1; i++) {
    int a, b;
    cin >> a >> b;
    g[a].push_back(b);
    g[b].push_back(a);
  }

  subtreeSize.assign(ng, -1);
  removed.assign(ng, false);
  allDists.assign(ng, 0);

  answer = 0;
  decompose(1);

  cout << answer << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../tester.h"
int main() {
  test("ex0");
  // test("ex1");
  return 0;
}
#endif
