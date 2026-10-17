#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int n;
string A, B;
int N;
vector<int> primes;

void buildPrimes() {
    const int LIM = 31623;
    vector<bool> isPrime(LIM + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= LIM; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= LIM; j += i)
                isPrime[j] = false;
        }
    }
    for (int i = 2; i <= LIM; ++i)
        if (isPrime[i]) primes.push_back(i);
}

bool matches(int val, const string &pat) {
    for (int i = n - 1; i >= 0; --i) {
        int d = val % 10;
        val /= 10;
        if (pat[i] != '?' && pat[i] - '0' != d) return false;
    }
    return true;
}

void genNumbers(const string &pat, int pos, int val, vector<int> &out) {
    if (pos == n) {
        if (val != 0) out.push_back(val);
        return;
    }
    if (pat[pos] != '?') {
        genNumbers(pat, pos + 1, val * 10 + (pat[pos] - '0'), out);
    } else {
        for (int d = 0; d <= 9; ++d)
            genNumbers(pat, pos + 1, val * 10 + d, out);
    }
}

void factorize(int x, vector<pair<int, int>> &fac) {
    fac.clear();
    for (int p : primes) {
        if (1LL * p * p > x) break;
        if (x % p == 0) {
            int cnt = 0;
            while (x % p == 0) {
                x /= p;
                ++cnt;
            }
            fac.push_back({p, cnt});
        }
    }
    if (x > 1) fac.push_back({x, 1});
}

void genDivisors(const vector<pair<int, int>> &fac, int idx, int cur, vector<int> &divs) {
    if (idx == (int)fac.size()) {
        divs.push_back(cur);
        return;
    }
    int p = fac[idx].first;
    int e = fac[idx].second;
    ll mul = 1;
    for (int i = 0; i <= e; ++i) {
        genDivisors(fac, idx + 1, cur * mul, divs);
        mul *= p;
    }
}

bool hasMultiple(int d, const string &pat) {
    if (d <= 0 || d > N) return false;
    int lim = N / d;
    for (int k = 1; k <= lim; ++k) {
        int val = k * d;
        if (matches(val, pat)) return true;
    }
    return false;
}

int run(istream &cin, ostream &cout) {
  ios_base::sync_with_stdio(0), cin.tie(0);

    cin >> n;
    cin >> A >> B;

    N = 1;
    for (int i = 0; i < n; ++i) N *= 10;
    --N;

    buildPrimes();

    int qA = count(A.begin(), A.end(), '?');
    int qB = count(B.begin(), B.end(), '?');

    string enumPat, otherPat;
    if (qA <= qB) {
        enumPat = A;
        otherPat = B;
    } else {
        enumPat = B;
        otherPat = A;
    }
    int qEnum = min(qA, qB);

    // If both patterns are almost completely free, scan d downwards.
    if (qEnum > 7) {
        // Special case: both all '?'
        if (qEnum == n) {
            cout << N << '\n';
            return 0;
        }
        for (int d = N; d >= 1; --d) {
            if (hasMultiple(d, A) && hasMultiple(d, B)) {
                cout << d << '\n';
                return 0;
            }
        }
        return 0;
    }

    // Generate all numbers matching the pattern with fewer '?'.
    vector<int> nums;
    long long cnt = 1;
    for (char c : enumPat)
        if (c == '?') cnt *= 10;
    nums.reserve((size_t)min(cnt, 10000000LL));
    genNumbers(enumPat, 0, 0, nums);
    sort(nums.begin(), nums.end(), greater<int>());

    int best = 0;
    vector<pair<int, int>> fac;
    vector<int> divs;

    for (int x : nums) {
        if (x <= best) break;

        factorize(x, fac);
        divs.clear();
        genDivisors(fac, 0, 1, divs);
        sort(divs.begin(), divs.end(), greater<int>());

        for (int d : divs) {
            if (d <= best) break;
            if (hasMultiple(d, otherPat)) {
                best = d;
                break;
            }
        }
    }

    cout << best << '\n';
    return 0;
}

#ifndef TEST
int main() { run(cin, cout); }
#else
#include "../../../../tester.h"
int main() {
  test("nwd0a");
  test("nwd0b");
  test("nwd0c");
  test("nwd0d");

  // for (int i = 10001; i < 100000; i++) test(format("net/in/nwd{}", i), i % 5000 == 0);
  // for (int i = 1; i < 10000; i++) test(format("net/in2/nwd{}", i), i % 500 == 0);
  // for (int i = 1; i < 1000; i++) test(format("net/in3/nwd{}", i), i % 50 == 0);

  for (int i = 10; i < 100; i++) test(format("net/sub1/0{}", i), i % 50 == 0);
  for (int i = 10; i < 100; i++) test(format("net/sub2/0{}", i), i % 50 == 0);
  for (int i = 10; i < 100; i++) test(format("net/sub3/0{}", i), i % 50 == 0);
  for (int i = 10; i < 100; i++) test(format("net/sub4/0{}", i), i % 50 == 0);
  // for (int i = 10; i < 100; i++) test(format("net/sub5/0{}", i), i % 50 == 0);

  for (int i = 1; i < 10000; i++) test(format("net/testy/sub0/{}", i), i % 5000 == 0);
  for (int i = 1; i < 10000; i++) test(format("net/testy/sub1/{}", i), i % 5000 == 0);
  // for (int i = 1; i < 10000; i++) test(format("net/testy/sub3/{}", i), i % 5000 == 0);
  return 0;
}
#endif
