#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

int n;
vector<vector<int>> g;
vector<int> childSize;

int dfsSize(int v, int p = -1) {
  int size = 1;
  for (int c : g[v]) {
    if (c == p) continue;
    size += dfsSize(c, v);
  }
  childSize[v] = size;
  return size;
}

int findCentroid(int v, int p = -1) {
  for (int c : g[v]) {
    if (c == p) continue;
    if (childSize[c] > n/2)
      return findCentroid(c, v);
  }
  return v;
}

vector<int> findCentroids(int v) {
  int cent = findCentroid(v);
  for (int c : g[cent]) {
    int cs = childSize[c] > childSize[cent] ? n - childSize[cent] : childSize[c];
    if (cs*2 == n) return {cent, c};
  }
  return {cent};
}

vector<int> cents;
vector<vector<int>> distsToCent;
void bfs(int s, vector<int> &dists) {
  vector<int> toVisit{s};
  for (int v : toVisit) dists[v] = 0;

  for (int d = 1; !toVisit.empty(); d++) {
    vector<int> toVisitCopy = toVisit;
    toVisit.clear();
    for (int v : toVisitCopy) {
      for (int c : g[v]) {
        if (dists[c] != INT_MAX) continue;
        dists[c] = d;
        toVisit.push_back(c);
      }
    }
  }
}

struct Seg {
  int n;
  vector<ll> t;

  Seg(const vector<ll> &arr = {}) : n(arr.size()), t(n*2) {
    for (int i = 0; i < n; i++) t[i+n] = arr[i];
    for (int i = n-1; i > 1; i--) t[i] = t[i<<1]+t[i<<1|1];
  }

  ll query(int l, int r) {
    ll res = 0;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
      if (l&1) res += t[l++];
      if (r&1) res += t[--r];
    }
    return res;
  }

  void inc(int x, ll v) {
    for (t[x+=n] += v; x > 1; x >>= 1) t[x>>1] = t[x]+t[x^1];
  }
};

vector<Seg> seg;
vector<vector<vector<ll>>> minToC;
vector<set<int>> sets;
ll calc(int a, bool againstB) {
  ll sum = 0;
  int d0 = distsToCent[0][a];
  int d1 = distsToCent[1][a];
  int d = min(d0, d1);

  int l, r;
  if (againstB) {
    l = d+1;
    r = n;
  } else {
    r = d;
    l = 0;
  }
  sum += seg[againstB].query(l, r);

  int closer = cents.size() == 1 ? 0 : d0 < d1;
  sum += minToC[againstB][closer][d];

  // exclude a == b
  if (sets[againstB].contains(a)) {
    int b = a;
    int db0 = distsToCent[0][b];
    int db1 = distsToCent[1][b];
    int db = min(db0, db1);
    sum -= db >= d;
  }
  return sum;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  cin >> n;
  g.assign(n+1, {});
  for (int i = 0; i < n-1; i++) {
    int a, b;
    cin >> a >> b;
    g[a].push_back(b);
    g[b].push_back(a);
  }

  childSize.assign(n+1, 0);
  dfsSize(1);

  cents = findCentroids(1);
  distsToCent.assign(2, vector<int>(n+1, INT_MAX));
  bfs(cents[0], distsToCent[0]);
  if (cents.size() == 2) bfs(cents[1], distsToCent[1]);

  int sa, sb, q;
  cin >> sa >> sb >> q;
  vector<vector<int>> arrs(2);
  vector<int> Aarr(sa), Barr(sb);
  for (int i = 0; i < sa; i++) cin >> Aarr[i];
  for (int i = 0; i < sb; i++) cin >> Barr[i];

  sets = {
    set<int>(Aarr.begin(), Aarr.end()),
    set<int>(Barr.begin(), Barr.end())
  };

  minToC.assign(2, vector<vector<ll>>(2, vector<ll>(n)));

  seg.assign(2, Seg());
  for (int t = 0; t < 2; t++) {
    vector<ll> distCounts(n);
    for (int b : sets[t]) {
      int d0 = distsToCent[0][b];
      int d1 = distsToCent[1][b];
      int d = min(d0, d1);
      distCounts[d]++;

      bool closer = cents.size() == 1 ? 0 : d0 < d1;
      minToC[t][closer][d]++;
    }
    seg[t] = Seg(distCounts);
  }

  ll sum = 0;
  for (int a : sets[0]) sum += calc(a, 1);
  cout << sum << '\n';

  while (q--) {
    char z, t;
    int w;
    cin >> z >> t >> w;

    int d0 = distsToCent[0][w];
    int d1 = distsToCent[1][w];
    int d = min(d0, d1);

    bool closer = cents.size() == 1 ? 0 : d0 < d1;

    int diffSign = t == '+' ? 1 : -1;
    bool isB = z == 'B';

    if (t == '+') {
      sets[isB].insert(w);
    } else {
      sets[isB].erase(w);
    }

    minToC[isB][closer][d] += diffSign;
    seg[isB].inc(d, diffSign);
    ll diff = calc(w, !isB);

    sum += diff * diffSign;
    cout << sum << '\n';
  }

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../../tester.h"
int main() {
  test("ex0");
  test("ex1");
  test("ex2");
  test("ex3");
  test("ex4");
  return 0;
}
#endif
