#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Term {
    long long a;
    int b, c, d;
    Term(long long a=0, int b=0, int c=0, int d=0) : a(a), b(b), c(c), d(d) {}
    bool operator==(const Term& o) const {
        return b == o.b && c == o.c && d == o.d;
    }
    bool operator<(const Term& o) const {
        if (b != o.b) return b > o.b;
        if (c != o.c) return c > o.c;
        return d > o.d;
    }
};

class Poly {
public:
    int n;
    Term* t;
    Poly() : n(0), t(nullptr) {}
    Poly(int n) : n(n) {
        if (n > 0) t = new Term[n];
        else t = nullptr;
    }
    Poly(const Poly& o) : n(o.n) {
        if (n > 0) {
            t = new Term[n];
            for (int i = 0; i < n; ++i) t[i] = o.t[i];
        } else {
            t = nullptr;
        }
    }
    Poly(Poly&& o) noexcept : n(o.n), t(o.t) {
        o.n = 0;
        o.t = nullptr;
    }
    Poly& operator=(const Poly& o) {
        if (this != &o) {
            delete[] t;
            n = o.n;
            if (n > 0) {
                t = new Term[n];
                for (int i = 0; i < n; ++i) t[i] = o.t[i];
            } else {
                t = nullptr;
            }
        }
        return *this;
    }
    Poly& operator=(Poly&& o) noexcept {
        if (this != &o) {
            delete[] t;
            n = o.n;
            t = o.t;
            o.n = 0;
            o.t = nullptr;
        }
        return *this;
    }
    ~Poly() {
        delete[] t;
    }

    void simplify() {
        if (n == 0) return;
        std::sort(t, t + n);
        int m = 0;
        for (int i = 0; i < n; ++i) {
            if (m > 0 && t[i] == t[m - 1]) {
                t[m - 1].a += t[i].a;
            } else {
                t[m++] = t[i];
            }
        }
        int k = 0;
        for (int i = 0; i < m; ++i) {
            if (t[i].a != 0) {
                t[k++] = t[i];
            }
        }
        n = k;
    }

    Poly operator+(const Poly& o) const {
        Poly res(n + o.n);
        for (int i = 0; i < n; ++i) res.t[i] = t[i];
        for (int i = 0; i < o.n; ++i) res.t[n + i] = o.t[i];
        res.simplify();
        return res;
    }

    Poly operator-(const Poly& o) const {
        Poly res(n + o.n);
        for (int i = 0; i < n; ++i) res.t[i] = t[i];
        for (int i = 0; i < o.n; ++i) {
            res.t[n + i] = o.t[i];
            res.t[n + i].a = -res.t[n + i].a;
        }
        res.simplify();
        return res;
    }

    Poly operator*(const Poly& o) const {
        Poly res(n * o.n);
        int k = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < o.n; ++j) {
                res.t[k++] = Term(t[i].a * o.t[j].a, t[i].b + o.t[j].b, t[i].c + o.t[j].c, t[i].d + o.t[j].d);
            }
        }
        res.simplify();
        return res;
    }

    Poly derivate() const {
        Poly res(n * 3);
        int k = 0;
        for (int i = 0; i < n; ++i) {
            if (t[i].b > 0) {
                res.t[k++] = Term(t[i].a * t[i].b, t[i].b - 1, t[i].c, t[i].d);
            }
            if (t[i].c > 0) {
                res.t[k++] = Term(t[i].a * t[i].c, t[i].b, t[i].c - 1, t[i].d + 1);
            }
            if (t[i].d > 0) {
                res.t[k++] = Term(-t[i].a * t[i].d, t[i].b, t[i].c + 1, t[i].d - 1);
            }
        }
        res.n = k;
        res.simplify();
        return res;
    }

    void print() const {
        if (n == 0) {
            cout << "0";
            return;
        }
        for (int i = 0; i < n; ++i) {
            if (i > 0 && t[i].a > 0) cout << "+";
            if (t[i].a < 0) cout << "-";
            
            long long abs_a = abs(t[i].a);
            bool is_const = (t[i].b == 0 && t[i].c == 0 && t[i].d == 0);
            if (abs_a != 1 || is_const) {
                cout << abs_a;
            }
            
            if (t[i].b > 0) {
                cout << "x";
                if (t[i].b > 1) cout << "^" << t[i].b;
            }
            if (t[i].c > 0) {
                cout << "sin";
                if (t[i].c > 1) cout << "^" << t[i].c;
                cout << "x";
            }
            if (t[i].d > 0) {
                cout << "cos";
                if (t[i].d > 1) cout << "^" << t[i].d;
                cout << "x";
            }
        }
    }
};

class Frac {
public:
    Poly p, q;
    Frac() {}
    Frac(long long x) {
        p = Poly(1);
        p.t[0] = Term(x, 0, 0, 0);
        q = Poly(1);
        q.t[0] = Term(1, 0, 0, 0);
    }
    Frac(const Poly& p, const Poly& q) : p(p), q(q) {}

    Frac operator+(const Frac& o) const {
        return Frac(p * o.q + q * o.p, q * o.q);
    }
    Frac operator-(const Frac& o) const {
        return Frac(p * o.q - q * o.p, q * o.q);
    }
    Frac operator*(const Frac& o) const {
        return Frac(p * o.p, q * o.q);
    }
    Frac operator/(const Frac& o) const {
        return Frac(p * o.q, q * o.p);
    }
    Frac derivate() const {
        return Frac(p.derivate() * q - p * q.derivate(), q * q);
    }
    void print() const {
        if (p.n == 0) {
            cout << "0\n";
            return;
        }
        bool q_is_one = (q.n == 1 && q.t[0].a == 1 && q.t[0].b == 0 && q.t[0].c == 0 && q.t[0].d == 0);
        if (q_is_one) {
            p.print();
            cout << "\n";
        } else {
            if (p.n > 1) {
                cout << "(";
                p.print();
                cout << ")";
            } else {
                p.print();
            }
            cout << "/";
            if (q.n > 1) {
                cout << "(";
                q.print();
                cout << ")";
            } else {
                q.print();
            }
            cout << "\n";
        }
    }
};

Frac parseExpr(const string& s, int& i);
Frac parseTerm(const string& s, int& i);
Frac parseFactor(const string& s, int& i);
Frac parseBase(const string& s, int& i);

Frac parseExpr(const string& s, int& i) {
    Frac res(0);
    int sign = 1;
    if (i < s.length() && (s[i] == '+' || s[i] == '-')) {
        if (s[i] == '-') sign = -1;
        i++;
    }
    res = parseTerm(s, i);
    if (sign == -1) res = Frac(0) - res;

    while (i < s.length() && (s[i] == '+' || s[i] == '-')) {
        char op = s[i++];
        Frac nextTerm = parseTerm(s, i);
        if (op == '+') res = res + nextTerm;
        else res = res - nextTerm;
    }
    return res;
}

Frac parseTerm(const string& s, int& i) {
    Frac res = parseFactor(s, i);
    while (i < s.length() && (s[i] == '*' || s[i] == '/')) {
        char op = s[i++];
        Frac nextFactor = parseFactor(s, i);
        if (op == '*') res = res * nextFactor;
        else res = res / nextFactor;
    }
    return res;
}

Frac parseFactor(const string& s, int& i) {
    if (i < s.length() && s[i] == '(') {
        i++;
        Frac res = parseExpr(s, i);
        if (i < s.length() && s[i] == ')') i++;
        return res;
    }
    return parseBase(s, i);
}

Frac parseBase(const string& s, int& i) {
    long long a = 1;
    int b = 0, c = 0, d = 0;
    bool has_num = false;
    
    if (i < s.length() && isdigit(s[i])) {
        a = 0;
        while (i < s.length() && isdigit(s[i])) {
            a = a * 10 + (s[i] - '0');
            i++;
        }
        has_num = true;
    }
    
    while (i < s.length()) {
        if (i < s.length() && s[i] == 'x') {
            i += 1;
            int p = 1;
            if (i < s.length() && s[i] == '^') {
                i++;
                p = 0;
                while (i < s.length() && isdigit(s[i])) {
                    p = p * 10 + (s[i] - '0');
                    i++;
                }
            }
            b += p;
        } else if (i + 2 < s.length() && s.substr(i, 3) == "sin") {
            i += 3;
            int p = 1;
            if (i < s.length() && s[i] == '^') {
                i++;
                p = 0;
                while (i < s.length() && isdigit(s[i])) {
                    p = p * 10 + (s[i] - '0');
                    i++;
                }
            }
            if (i < s.length() && s[i] == 'x') i++;
            c += p;
        } else if (i + 2 < s.length() && s.substr(i, 3) == "cos") {
            i += 3;
            int p = 1;
            if (i < s.length() && s[i] == '^') {
                i++;
                p = 0;
                while (i < s.length() && isdigit(s[i])) {
                    p = p * 10 + (s[i] - '0');
                    i++;
                }
            }
            if (i < s.length() && s[i] == 'x') i++;
            d += p;
        } else {
            break;
        }
    }
    
    Poly p(1);
    p.t[0] = Term(a, b, c, d);
    Poly q(1);
    q.t[0] = Term(1, 0, 0, 0);
    return Frac(p, q);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    if (cin >> s) {
        int i = 0;
        Frac f = parseExpr(s, i);
        f.print();
        Frac df = f.derivate();
        df.print();
    }
    return 0;
}
