/*
  Non-negative BigInt, BASE = 1e9, little-endian.
  Subtraction requires x >= y; division requires y > 0.

  n, m: number of blocks, ceil(decimal digits / 9).
  Memory                  : O(n)
  Input / Output          : O(n)
  Compare / Add / Sub     : O(max(n, m))
  Mul / Div / Mod scalar  : O(n)
  Mul / Div / Mod BigInt  : O(n * m)
*/

struct BigInt {
  static constexpr int BASE = 1000000000, WIDTH = 9;
  vector<int> a;

  BigInt(long long x = 0) {
    assert(x >= 0);
    for (; x; x /= BASE) a.push_back(x % BASE);
  }

  explicit BigInt(const string &s) {
    for (int i = (int)s.size(); i > 0; i -= WIDTH) {
      int j = max(0, i - WIDTH);
      a.push_back(stoi(s.substr(j, i - j)));
    }
    trim();
  }

  void trim() {
    while (!a.empty() && a.back() == 0) a.pop_back();
  }

  bool isZero() const { return a.empty(); }

  // Comparison
  bool operator<(const BigInt &b) const {
    if (a.size() != b.a.size()) return a.size() < b.a.size();
    for (int i = (int)a.size() - 1; i >= 0; i--)
      if (a[i] != b.a[i]) return a[i] < b.a[i];
    return false;
  }

  bool operator==(const BigInt &b) const { return a == b.a; }
  bool operator!=(const BigInt &b) const { return !(*this == b); }
  bool operator>(const BigInt &b) const { return b < *this; }
  bool operator<=(const BigInt &b) const { return !(b < *this); }
  bool operator>=(const BigInt &b) const { return !(*this < b); }

  // Addition
  BigInt operator+(const BigInt &b) const {
    BigInt c;
    int n = max(a.size(), b.a.size()), carry = 0;
    for (int i = 0; i < n || carry; i++) {
      int v = carry;
      if (i < (int)a.size()) v += a[i];
      if (i < (int)b.a.size()) v += b.a[i];
      c.a.push_back(v % BASE);
      carry = v / BASE;
    }
    return c;
  }

  // Subtraction
  BigInt operator-(const BigInt &b) const {
    assert(*this >= b);
    BigInt c = *this;
    int borrow = 0;
    for (int i = 0; i < (int)a.size(); i++) {
      int v = a[i] - borrow
            - (i < (int)b.a.size() ? b.a[i] : 0);
      borrow = v < 0;
      c.a[i] = v + borrow * BASE;
    }
    c.trim();
    return c;
  }

  // Multiplication
  BigInt operator*(const BigInt &b) const {
    if (isZero() || b.isZero()) return 0;
    BigInt c;
    c.a.resize(a.size() + b.a.size());
    for (int i = 0; i < (int)a.size(); i++) {
      long long carry = 0;
      for (int j = 0; j < (int)b.a.size() || carry; j++) {
        long long v = c.a[i + j] + carry;
        if (j < (int)b.a.size()) v += 1LL * a[i] * b.a[j];
        c.a[i + j] = v % BASE;
        carry = v / BASE;
      }
    }
    c.trim();
    return c;
  }

  // Normalized long division: {quotient, remainder}.
  pair<BigInt, BigInt> divmod(const BigInt &b) const {
    assert(!b.isZero());
    if (*this < b) return {0, *this};

    int norm = BASE / (b.a.back() + 1);
    BigInt x = *this * norm, y = b * norm, q, r;
    int m = y.a.size();
    q.a.resize(x.a.size());

    for (int i = (int)x.a.size() - 1; i >= 0; i--) {
      r.a.insert(r.a.begin(), x.a[i]);
      r.trim();

      long long s1 = (int)r.a.size() > m ? r.a[m] : 0;
      long long s2 = (int)r.a.size() >= m ? r.a[m - 1] : 0;
      long long d = min(1LL * BASE - 1,
                        (s1 * BASE + s2) / y.a.back());

      BigInt p = y * d;
      while (r < p) p = p - y, --d;
      r = r - p;
      q.a[i] = d;
    }

    q.trim();
    return {q, r / norm};
  }

  BigInt operator/(const BigInt &b) const { return divmod(b).first; }
  BigInt operator%(const BigInt &b) const { return divmod(b).second; }

  // Scalar division: {quotient, remainder}.
  pair<BigInt, long long> divmod(long long k) const {
    assert(k > 0);

    if (k > BASE) {
      auto [q, r] = divmod(BigInt(k));
      long long rem = 0;
      for (int i = (int)r.a.size() - 1; i >= 0; i--)
        rem = rem * BASE + r.a[i];
      return {q, rem};
    }

    BigInt q = *this;
    long long rem = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
      rem = rem * BASE + a[i];
      q.a[i] = rem / k;
      rem %= k;
    }
    q.trim();
    return {q, rem};
  }

  BigInt operator/(long long k) const { return divmod(k).first; }
  long long operator%(long long k) const { return divmod(k).second; }

  // Print without trailing newline.
  void print() const {
    if (isZero()) { cout << 0; return; }
    cout << a.back();
    for (int i = (int)a.size() - 2; i >= 0; i--) {
      string s = to_string(a[i]);
      cout << string(WIDTH - s.size(), '0') << s;
    }
  }
};
/*
  BigInt a = 123;
  BigInt b("123456789123456789123456789");

  // Input
  string s;
  cin >> s;
  BigInt x(s);

  // BigInt arithmetic
  BigInt c = a + b;
  c = b - a;
  c = a * b;
  c = b / a;
  c = b % a;

  // Scalar arithmetic
  c = a + 10;
  c = a - 10;
  c = a * 10;
  c = a / 10;
  long long rem = a % 10;

  // Comparison
  a < b;
  a <= b;
  a > b;
  a >= b;
  a == b;
  a != b;

  // Quotient and remainder
  auto [q, r] = a.divmod(b);
  auto [q2, r2] = a.divmod(10);

  // Output
  c.print();
  cout << '\n';
*/