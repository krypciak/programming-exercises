#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;

vector<vector<int>> g;
vector<vector<int>> rg;
void push(int a, int b) {
  g [a].push_back(b);
  rg[b].push_back(a);
}

void pushOr(int a, int b) {
  push(a+1, b);
  push(b+1, a);
}

void pushAssignTrue(int a) {
  push(a+1, a);
}

vector<int> post;
vector<char> visited;

vector<int> gSid;

void dfsPost(int v) {
  visited[v] = true;
  for (int u : g[v]) {
    if (visited[u]) continue;
    dfsPost(u);
  }
  post.push_back(v);
}

void postOrder() {
  int n = (int)g.size();
  visited.assign(n, false);
  post.clear();
  post.reserve(n);
  for (int v = 1; v < n; v++) {
    if (visited[v]) continue;
    dfsPost(v);
  }
}

void dfsSSS(int v, int sid) {
  gSid[v] = sid;
  for (int u : rg[v]) {
    if (gSid[u] != -1) continue;
    dfsSSS(u, sid);
  }
}

void calcSSS() {
  int n = (int)g.size();
  postOrder();
  reverse(post.begin(), post.end());

  gSid.assign(n, -1);
  int sid = 0;
  for (int v : post) {
    if (gSid[v] != -1) continue;
    dfsSSS(v, sid);
    sid++;
  }
}

bool canSolve(int n, int k, const vector<int> &colors) {
  map<ll, vector<int>> uccidToFid;

  for (int i = 1; i < n; i++) {
    int a = colors[i-1];
    int b = colors[i];
    ll uid = (ll)a << 32 | b;
    uccidToFid[uid].push_back(i);
  }

  int gHelperOffset = (n+1)*2;
  int gsize = gHelperOffset + (n+1)*4;
  g .assign(gsize, {});
  rg.assign(gsize, {});

  pushAssignTrue(1*2);
  pushAssignTrue((n-1)*2);

  for (int i = 1; i < n-1; i++) {
    int a = i*2;
    int b = (i+1)*2;
    pushOr(a, b);
  }

  int vc = gHelperOffset;
  for (const auto &[_, arr] : uccidToFid) {
    int s = (int)arr.size();
    if (s <= 1) continue;
    int lStart = vc;
    for (int i = 0; i < s; i++, vc+=2) {
      int a = arr[i]*2;
      int l = vc;
      push(l, a+1);
      if (i > 0) {
        int l1 = vc-2;
        push(l, l1);
      }
    }
    int rStart = vc;
    for (int i = 0; i < s; i++, vc += 2) {
      int a = arr[i]*2;
      int r = vc;
      push(r, a+1);
      if (i < s-1) {
        int r1 = vc+2;
        push(r, r1);
      }
    }
    for (int i = 0; i < s; i++) {
      int a = arr[i]*2;
      if (i > 0) {
        int l = lStart + (i-1)*2;
        push(a, l);
      }
      if (i < s-1) {
        int r = rStart + (i+1)*2;
        push(a, r);
      }
    }
  }

  calcSSS();

  for (int i = 1; i < n; i++) {
    int a = i*2;
    int  vSid = gSid[a];
    int nvSid = gSid[a+1];
    if (vSid == nvSid) return false;
  }

  return true;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int t;
  cin >> t;
  while (t--) {
    int n, k;
    cin >> n >> k;
    vector<int> colors(n);
    for (int i = 0; i < n; i++) cin >> colors[i];

    if (canSolve(n, k, colors)) {
      cout << "TAK" << '\n';
    } else {
      cout << "NIE" << '\n';
    }
  }
  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../../tester.h"
int main() {
  test("ex0");
  return 0;
}
#endif
