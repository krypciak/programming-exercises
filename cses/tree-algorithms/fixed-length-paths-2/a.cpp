#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

int ng;
int klo;
int khi;
vector<vector<int>> g;
ll answer;

vector<int> subtreeSize;
vector<bool> toIgnore;

vector<int> dists;
vector<int> distsTotal;

int getSubtreeSize(int v, int p = -1) {
  int size = 1;
  for (int c : g[v]) {
    if (c == p or toIgnore[c]) continue;
    size += getSubtreeSize(c, v);
  }
  subtreeSize[v] = size;
  return size;
}

int findCentroid(int v, int treeSize, int p = -1) {
  for (int c : g[v]) {
    if (c == p or toIgnore[c]) continue;
    if (subtreeSize[c]*2 > treeSize)
      return findCentroid(c, treeSize, v);
  }
  return v;
}

int getDists(int v, int p, int d) {
  int maxDepth = d;
  dists[d]++;
  if (d >= khi) return maxDepth;
  for (int c : g[v]) {
    if (c == p or toIgnore[c]) continue;
    int nmd = getDists(c, v, d+1);
    maxDepth = max(maxDepth, nmd);
  }
  return maxDepth;
}

void process(int cent) {
  distsTotal[0] = 1;

  int allMaxDepth = 0;

  ll partialSum = 0;

  for (int c : g[cent]) {
    if (toIgnore[c]) continue;

    int maxDepth = getDists(c, cent, 1);
    allMaxDepth = max(allMaxDepth, maxDepth);

    ll sum = partialSum;

    for (int d = 1; d <= maxDepth; d++) {
      int ihi = khi-d;
      int ilo = klo-d;

      if (ilo >= 0) sum += distsTotal[ilo];
      if (d > 1) sum -= distsTotal[ihi+1];

      answer += sum * dists[d];
    }

    for (int i = klo; i <= min(khi-1, maxDepth); i++) partialSum += dists[i];

    for (int d = 1; d <= maxDepth; d++) distsTotal[d] += dists[d];
    for (int d = 1; d <= maxDepth; d++) dists[d] = 0;
  }
  for (int d = 0; d <= allMaxDepth; d++) distsTotal[d] = 0;
}

void decompose(int v) {
  int treeSize = getSubtreeSize(v);
  int cent = findCentroid(v, treeSize);

  process(cent);
  toIgnore[cent] = true;
  for (int c : g[cent]) {
    if (toIgnore[c]) continue;
    decompose(c);
  }
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int n;
  cin >> n >> klo >> khi;

  ng = n+1;
  g.assign(ng, {});
  for (int i = 0; i < n-1; i++) {
    int a, b;
    cin >> a >> b;
    g[a].push_back(b);
    g[b].push_back(a);
  }

  answer = 0;
  subtreeSize.assign(ng, -1);
  toIgnore.assign(ng, false);
  dists.assign(khi+1, 0);
  distsTotal.assign(khi+1, 0);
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
