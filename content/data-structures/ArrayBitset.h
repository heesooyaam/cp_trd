/**
 * Author: cp_trd
 * License: CC0
 * Description: Динамический битсет как массив: индекс 0 слева в str().
 *  Все отрезки [l,r). slice(l,r)[i] = a[l+i]. apply(l,r,b,op)
 *  применяет к a[l+i] бит b[i]; размер b обязан равняться r-l.
 *  op: \texttt{\^{}} XOR, | OR, \& AND, = копирование. Самоналожение допустимо.
 *  fill/flip меняют отрезок; count считает единицы. shift(k) возвращает
 *  новый битсет той же длины: положительный k сдвигает к большим индексам,
 *  отрицательный -- к меньшим; освободившиеся позиции нулевые.
 *  Например, 10110.shift(1) = 01011. Блоки a напрямую не менять.
 * Usage: ArrayBitset a(130), b(65, true); a.apply(3,68,b,'^');
 *  auto c = a.slice(2,70); a.set(0, true); bool x = a[0];
 * Time: get/set O(1); отрезок O(1+(r-l)/64); shift O(1+n/64), str O(n)
 */
#pragma once
struct ArrayBitset {
    int n;
    vector<uint64_t> a;
    static uint64_t mask(int k) {
        return ~uint64_t(0) >> (64 - k);
    }
    ArrayBitset(int n = 0, bool value = false)
        : n(n), a((n + 63) / 64, value ? ~uint64_t(0) : 0) {
        if (n % 64) {
            a.back() &= mask(n % 64);
        }
    }
    bool operator[](int i) const {
        assert(0 <= i && i < n);
        return (a[i / 64] >> (i % 64)) & 1;
    }
    void set(int i, bool value) {
        assert(0 <= i && i < n);
        uint64_t m = uint64_t(1) << (i % 64);
        a[i / 64] = (a[i / 64] & ~m) | (value ? m : 0);
    }
    // До 64 бит начиная с pos; за концом нули.
    uint64_t word(int pos) const {
        int j = pos / 64, s = pos % 64;
        if (pos >= n) {
            return 0;
        }
        uint64_t x = a[j] >> s;
        if (s && j + 1 < int(a.size())) {
            x |= a[j + 1] << (64 - s);
        }
        return x;
    }
    ArrayBitset slice(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        ArrayBitset b(r - l);
        for (int i = 0; i < b.n; i += 64) {
            b.a[i / 64] =
                word(l + i) & mask(min<int>(64, b.n - i));
        }
        return b;
    }
    void apply(int l, int r, const ArrayBitset &b,
               char op = '^') {
        assert(0 <= l && l <= r && r <= n && b.n == r - l);
        assert(op == '^' || op == '|' || op == '&' ||
               op == '=');
        if (this == &b) {
            auto copy = b;
            apply(l, r, copy, op);
            return;
        }
        for (int i = l; i < r;) {
            int s = i % 64, k = min<int>(64 - s, r - i);
            uint64_t m = mask(k) << s,
                     x = (b.word(i - l) << s) & m;
            uint64_t &v = a[i / 64];
            uint64_t y = op == '^'   ? v ^ x
                         : op == '|' ? v | x
                         : op == '&' ? v & x
                                     : x;
            v = (v & ~m) | (y & m);
            i += k;
        }
    }
    void fill(int l, int r, bool value) {
        assert(0 <= l && l <= r && r <= n);
        apply(l, r, ArrayBitset(r - l, value), '=');
    }
    void flip(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        apply(l, r, ArrayBitset(r - l, true), '^');
    }
    int count(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        int ans = 0;
        for (int i = l; i < r; i += 64) {
            ans +=
                popcount(word(i) & mask(min<int>(64, r - i)));
        }
        return ans;
    }
    ArrayBitset shift(int k) const {
        ArrayBitset b(n);
        if (k >= n || k <= -n) {
            return b;
        }
        int l = max<int>(0, k), r = min<int>(n, n + k);
        b.apply(l, r, slice(l - k, r - k), '=');
        return b;
    }
    string str() const {
        string s(n, '0');
        for (int i = 0; i < n; ++i) {
            s[i] += (*this)[i];
        }
        return s;
    }
};
