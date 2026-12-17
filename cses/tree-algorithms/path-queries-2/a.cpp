#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

struct Seg {
  int n;
  vector<ll> t;

  Seg(const vector<ll> &vals) : n(vals.size()), t(n*2) {
    for (int i = 0; i < n; i++) t[i+n] = vals[i];
    for (int i = n-1; i > 0; i--) t[i] = max(t[i<<1], t[i<<1|1]);
  }

  void set(int i, ll v) {
    for (t[i += n] = v; i > 1; i >>= 1) t[i>>1] = max(t[i], t[i^1]);
  }

  ll query(int l, int r) {
    r++;
    ll res = LLONG_MIN;
    for (l += n, r += n; r > l; r >>= 1, l >>= 1) {
      if (l&1) res = max(res, t[l++]);
      if (r&1) res = max(res, t[--r]);
    }
    return res;
  }
};

int n;
vector<vector<int>> g;

vector<int> parent;
vector<int> depth;
vector<int> heavy;
vector<int> head;
vector<int> pos;
int curPos;

Seg seg({});

int dfs(int v) {
  int size = 1;

  int p = parent[v];
  int d = depth[v];
  pair<int, int> heavyI = {-1, -1};

  for (int c : g[v]) {
    if (c == p) continue;
    parent[c] = v;
    depth [c] = d+1;
    int cSize = dfs(c);
    size += cSize;

    heavyI = max(heavyI, {cSize, c});
  }
  if (heavyI.first != -1) heavy[v] = heavyI.second;

  return size;
}

void decompose(int v, int h) {
  head[v] = h;
  pos[v] = curPos++;
  if (heavy[v] != -1) decompose(heavy[v], h);
  for (int c : g[v]) {
    if (c == parent[v] or c == heavy[v]) continue;
    decompose(c, c);
  }
}

void initHLD(int root) {
  parent.assign(n+1, 0);
  parent[root] = root;
  depth.assign(n+1, 0);
  heavy.assign(n+1, -1);
  head.assign(n+1, 0);
  pos.assign(n+1, 0);
  curPos = 0;

  dfs(root);
  decompose(root, root);
}

ll query(int a, int b) {
  ll res = LLONG_MIN;
  for (; head[a] != head[b]; b = parent[head[b]]) {
    if (depth[head[a]] > depth[head[b]]) swap(a, b);
    ll curHeavyPathMax = seg.query(pos[head[b]], pos[b]);
    res = max(res, curHeavyPathMax);
  }
  if (depth[a] > depth[b]) swap(a, b);

  ll lastHeavyPathMax = seg.query(pos[a], pos[b]);
  res = max(res, lastHeavyPathMax);
  return res;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int q;
  cin >> n >> q;
  vector<ll> vals(n);
  for (int i = 0; i < n; i++) cin >> vals[i];

  g.assign(n+1, {});
  for (int i = 0; i < n-1; i++) {
    int a, b;
    cin >> a >> b;
    g[a].push_back(b);
    g[b].push_back(a);
  }

  initHLD(1);
  vector<ll> orderedVals(n+1);
  for (int i = 1; i <= n; i++) orderedVals[pos[i]] = vals[i-1];
  seg = Seg(orderedVals);

  for (int qi = 0; qi < q; qi++) {
    int t;
    cin >> t;
    if (t == 1) {
      int s;
      ll x;
      cin >> s >> x;
      // change value at s to x
      seg.set(pos[s], x);
    } else {
      assert(t == 2);
      int a, b;
      cin >> a >> b;
      // query maximum between a and b
      ll res = query(a, b);
      cout << res << ' ';
    }
  }

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../tester.h"
int main() {
  test("ex0");
  test("ex1");
  test("ex2");
  return 0;
}
#endif
