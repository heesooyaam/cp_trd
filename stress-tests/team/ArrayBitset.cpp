#define main template_main
#include "../../content/contest/template.cpp"
#undef main
#include "../../content/data-structures/ArrayBitset.h"
#include "../../content/various/SimulatedAnnealing.h"
#include "../../content/geometry/Vec3.h"
int32_t main() {
    Vec3<double> ex(1,0,0), ey(0,1,0);
    auto ez=ex.cross(ey);
    assert(ez.x==0 && ez.y==0 && ez.z==1);
    assert(ex.dot(ey)==0 && ez.norm()==1);
    auto u=Vec3<double>(3,4,0).unit();
    assert(abs(u.norm()-1)<1e-12);
    mt19937 gen(781);
    for (int n : {0, 1, 2, 63, 64, 65, 127, 128, 129, 257}) {
        ArrayBitset a(n);
        string s(n, '0');
        for (int it = 0; it < 1000; ++it) {
            int l = gen() % (n + 1), r = gen() % (n + 1);
            if (l > r) {
                swap(l, r);
            }
            ArrayBitset b(r - l);
            string t(r - l, '0');
            for (int i = 0; i < r - l; ++i) {
                bool x = gen() % 2;
                b.set(i, x);
                t[i] += x;
            }
            char op = string("^|&=")[gen() % 4];
            a.apply(l, r, b, op);
            for (int i = l; i < r; ++i) {
                int x = s[i] - '0', y = t[i - l] - '0';
                s[i] = '0' + (op == '^'   ? x ^ y
                              : op == '|' ? x | y
                              : op == '&' ? x & y
                                          : y);
            }
            assert(a.str() == s);
            assert(a.slice(l, r).str() == s.substr(l, r - l));
            assert(a.count(l, r) ==
                   count(s.begin() + l, s.begin() + r, '1'));
            if (gen() % 2) {
                a.flip(l, r);
                for (int i = l; i < r; ++i) {
                    s[i] ^= 1;
                }
            } else {
                bool x = gen() % 2;
                a.fill(l, r, x);
                for (int i = l; i < r; ++i) {
                    s[i] = '0' + x;
                }
            }
            assert(a.str() == s);
            int k = int(gen() % (2 * n + 5)) - n - 2;
            string shifted(n, '0');
            for (int i = 0; i < n; ++i) {
                if (0 <= i + k && i + k < n) {
                    shifted[i + k] = s[i];
                }
            }
            assert(a.shift(k).str() == shifted);
            assert(a.shift(numeric_limits<int>::min())
                       .count(0, n) == 0);
            auto copy = a;
            copy.apply(0, n, copy, '^');
            assert(copy.count(0, n) == 0);
            copy = a;
            copy.apply(0, n, copy, '&');
            assert(copy.str() == s);
        }
        ArrayBitset ones(n, true);
        assert(ones.count(0, n) == n);
    }
    auto cost = [](const vector<int> &p) {
        double ans = 0;
        for (int i = 0; i < int(p.size()); ++i) {
            ans += (p[i] - i) * (p[i] - i);
        }
        return ans;
    };
    for (int n = 0; n < 20; ++n) {
        vector<int> p(n);
        iota(all(p), 0);
        shuffle(all(p), gen);
        auto [v, q] = anneal(p, cost, 1000, 10, 0.001, gen);
        assert(v == cost(q) && v <= cost(p));
        sort(all(q));
        for (int i = 0; i < n; ++i) {
            assert(q[i] == i);
        }
    }
    cout << "ArrayBitset and annealing passed\n";
}
