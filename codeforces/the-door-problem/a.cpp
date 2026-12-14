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

vector<int> post;
vector<bool> visited;

vector<vector<int>> sss;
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
  sss[sid].push_back(v);
  for (int u : rg[v]) {
    if (gSid[u] != -1) continue;
    dfsSSS(u, sid);
  }
}

void calcSSS() {
  int n = (int)g.size();
  postOrder();
  reverse(post.begin(), post.end());

  sss.clear();
  gSid.assign(n, -1);
  int sid = 0;
  for (int v : post) {
    if (gSid[v] != -1) continue;
    sss.push_back({});
    dfsSSS(v, sid);
    sid++;
  }
}

bool canSolve(int n, int m, const vector<bool> &initialStates, const vector<vector<int>> &doorLamps) {
  g.assign((m+1)*2, {});
  rg.assign((m+1)*2, {});
  for (int i = 1; i <= n; i++) {
    bool init = initialStates[i];
    int a = doorLamps[i][0];
    int b = doorLamps[i][1];
    if (init) {
      // (~a v b)    ^    (a v ~b)
      //  a =>  b         ~a => ~b
      // ~b => ~a          b => a
      push(a*2, b*2);     push(a*2+1, b*2+1);
      push(b*2+1, a*2+1); push(b*2, a*2);
    } else {
      // (a v b)
      // ~a => b
      // ~b => a
      push(a*2+1, b*2);
      push(b*2+1, a*2);
      push(a*2, b*2+1);
      push(b*2, a*2+1);
    }
  }
  // println("g: {}", g);

  calcSSS();
  // println("sss: {}", sss);

  for (int v = 1; v <= m; v++) {
    int  vSid = gSid[v*2];
    int nvSid = gSid[v*2+1];
    if (vSid == nvSid) return false;
  }
  return true;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int n, m;
  cin >> n >> m;
  vector<bool> initialStates(n+1);
  for (int i = 1; i <= n; i++) { int v; cin >> v; initialStates[i] = v; }

  vector<vector<int>> doorLamps(n+1);
  for (int i = 1; i <= m; i++) {
    int count;
    cin >> count;
    for (int j = 0; j < count; j++) {
      int s;
      cin >> s;
      doorLamps[s].push_back(i);
    }
  }
  for (int i = 1; i <= n; i++) assert(doorLamps[i].size() == 2);

  if (canSolve(n, m, initialStates, doorLamps)) {
    cout << "YES" << '\n';
  } else {
    cout << "NO" << '\n';
  }

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../tester.h"
int main() {
  test("ex1");
  test("ex2");
  test("ex3");
  test("ex4");
  return 0;
}
#endif
