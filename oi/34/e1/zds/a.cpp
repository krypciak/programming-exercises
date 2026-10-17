#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Project {
  int p;
  ll c, t;
  int id;
};

tuple<int, int, vector<Project>> parseInput(istream &cin) {
  int n, k;
  cin >> n >> k;
  vector<Project> projects(n);
  for (int i = 0; i < n; i++) {
    cin >> projects[i].p >> projects[i].c >> projects[i].t;
    projects[i].p--;
    projects[i].id = i + 1;
  }
  return {n, k, projects};
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  auto [n, k, projects] = parseInput(cin);

  sort(projects.begin(), projects.end(), [](const Project &a, const Project &b) {
    if (a.t != b.t) return a.t < b.t;
    return a.c > b.c;
  });
  
  vector<ll> S(n), B(n);
  {
    ll sum = 0, mx = LLONG_MIN;
    for (int i = 0; i < n; i++) {
      sum += projects[i].c;
      S[i] = sum;
      ll b = sum - projects[i].t;
      if (b > mx) mx = b;
      B[i] = mx;
    }
  }

  if (B[n - 1] <= 0) {
    cout << "TAK\n";
    for (int j = 0; j < k; j++) cout << -1 << "\n";
    return 0;
  }

  vector<ll> maxC(k, -1);
  vector<int> q;
  for (int i = 0; i < n; i++) {
    int p = projects[i].p;
    if (projects[i].c > maxC[p]) {
      maxC[p] = projects[i].c;
      q.push_back(i);
    }
  }
  int m = q.size();

  int K = 1 << k;
  vector<ll> dp(K, -1);
  vector<int> parentMask(K, -1);
  vector<int> parentProj(K, -1);
  vector<int> reachable;

  dp[0] = 0;
  reachable.push_back(0);

  for (int j = 0; j < m; j++) {
    int idx = q[j];
    int p = projects[idx].p;
    ll c = projects[idx].c;
    int bit = 1 << p;

    int sz = reachable.size();
    for (int t = 0; t < sz; t++) {
      int mask = reachable[t];
      if (mask & bit) continue;
      if (dp[mask] < 0) continue;
      int nmask = mask | bit;
      ll val = dp[mask] + c;
      if (val > dp[nmask]) {
        if (dp[nmask] < 0) reachable.push_back(nmask);
        dp[nmask] = val;
        parentMask[nmask] = mask;
        parentProj[nmask] = idx;
      }
    }

    ll threshold = (j < m - 1) ? B[q[j + 1] - 1] : B[n - 1];
    for (int t = 0; t < (int)reachable.size();) {
      int mask = reachable[t];
      if (dp[mask] >= 0 && dp[mask] < threshold) {
        dp[mask] = -1;
        reachable[t] = reachable.back();
        reachable.pop_back();
      } else {
        t++;
      }
    }

    if (reachable.empty()) {
      cout << "NIE" << '\n';
      return 0;
    }
  }

  int ansMask = -1;
  for (int mask : reachable) {
    if (dp[mask] >= 0) {
      ansMask = mask;
      break;
    }
  }

  if (ansMask == -1) {
    cout << "NIE" << '\n';
    return 0;
  }

  cout << "TAK" << '\n';

  vector<int> answer(k, -1);
  int mask = ansMask;
  while (mask != 0) {
    int idx = parentProj[mask];
    int pm = parentMask[mask];
    if (idx == -1) break;
    answer[projects[idx].p] = projects[idx].id;
    mask = pm;
  }

  for (int j = 0; j < k; j++) cout << answer[j] << '\n';

  return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#define TEST_OK
bool isTestOk(string inpS, string expS, string outS) {
  stringstream inp(inpS);
  auto [n, k, projects] = parseInput(inp);
  
  stringstream out(outS);
  string first;
  out >> first;

  stringstream exp(expS);
  string expFirst;
  exp >> expFirst;

  if (first != expFirst) return false;
  return true;

  // if (first == "NIE") {
  //   return true;
  // } else if (first == "TAK") {
  //   vector<int> dropped(k, -1);
  //   for (int i = 0; i < k; i++) {
  //     out >> dropped[i];
  //   }
  //   vector<bool> isDropped(n+1, false);
  //   for (int i = 0; i < k; i++) {
  //     if (dropped[i] == -1) continue;
  //     int id = dropped[i];
  //     if (id < 1 || id > n) return false;
  //     if (projects[id-1].p != i) return false;
  //     if (isDropped[id]) return false;
  //     isDropped[id] = true;
  //   }
  //   vector<Project> kept;
  //   for (int i = 0; i < n; i++) {
  //     if (!isDropped[projects[i].id]) {
  //       kept.push_back(projects[i]);
  //     }
  //   }
  //   sort(kept.begin(), kept.end(), [](const Project &a, const Project &b) {
  //     return a.t < b.t;
  //   });
  //   ll sum = 0;
  //   for (auto &pr : kept) {
  //     sum += pr.c;
  //     if (sum > pr.t) return false;
  //   }
  //   return true;
  // } else {
  //   return false;
  // }
}
#include "../../../../tester.h"
int main() {
  test("zds0a");
  test("zds0b");
  test("zds0c");
  // test("zds0d");

  for (int i = 1; i < 10000; i++) if (!test(format("zdany_semestr/{}", i), i % 1000 == 0)) return 0;
  for (int i = 1; i < 100000; i++) if (!test(format("testy/test_{}", i), i % 10000 == 0)) return 0;
  return 0;
}
#endif
