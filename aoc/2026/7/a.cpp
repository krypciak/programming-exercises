#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using pt = pair<int, int>;

pt parseCords(string str) {
  int commaI = str.find(',');
  int x = stoi(str.substr(0, commaI));
  int y = stoi(str.substr(commaI+1));
  return {x, y};
}

int run(istream &cin, ostream &cout, bool isPart2) {
  ios_base::sync_with_stdio(0), cin.tie(0);

  vector<string> eqs;
  unordered_set<string> ids;

  auto getId = [&](string str) {
    ids.insert(str);
    return str;
  };

  string str;
  while (cin >> str) {
    string idA = getId(str);
    cin >> str;
    assert(str == "is");
    cin >> str;
    if (str == "at") {
      cin >> str;
      auto [x, y] = parseCords(str);

      eqs.push_back(format("(assert (= x{} {}.0))", idA, x));
      eqs.push_back(format("(assert (= y{} {}.0))", idA, y));
    } else if (str == "between") {
      cin >> str;
      string idB = getId(str);
      cin >> str;
      assert(str == "and");
      cin >> str;
      string idC = getId(str);

      eqs.push_back(format("(assert (= (* 2.0 x{}) (+ x{} x{})))", idA, idB, idC));
      eqs.push_back(format("(assert (= (* 2.0 y{}) (+ y{} y{})))", idA, idB, idC));
    } else {
      auto [x, y] = parseCords(str);
      cin >> str;
      assert(str == "from");
      cin >> str;
      string idB = getId(str);

      eqs.push_back(format("(assert (= x{} (+ x{} {}.0)))", idA, idB, x));
      eqs.push_back(format("(assert (= y{} (+ y{} {}.0)))", idA, idB, y));
    }
  }

  ofstream eqsFile("equations.smt2");
  eqsFile << "(set-logic QF_LRA)\n";
  for (string id : ids) {
    eqsFile << "(declare-const x" << id << " Real)\n";
    eqsFile << "(declare-const y" << id << " Real)\n";
  }
  for (string eq : eqs) eqsFile << eq << '\n';
  eqsFile << "(check-sat)\n";

  eqsFile << "(get-value (xSHOVEL ySHOVEL))\n";
  eqsFile << "(get-value (xX yX))\n";

  return 0;
}

#ifndef TEST
int main() { run(cin, cout, false); }
#else
#include "../../../tester.h"
int main() {
  // test("part1ex", true, false);
  // test("part1", true, false);
  test("part2", true, true);
  return 0;
}
#endif
