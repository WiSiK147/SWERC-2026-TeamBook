/**
 * Author: Team
 * Description: Formal power series inverse (a[0] != 0), logarithm (a[0] == 1),
 * and exponential (a[0] == 0) modulo 998244353.
 * Time: O(N \log N)
 */
#pragma once
#include "NumberTheoreticTransform.h"

vl polyInv(const vl& a, int n) {
	vl b = {modpow(a[0], mod - 2)};
	while (sz(b) < n) {
		int m = sz(b) * 2;
		vl a1(a.begin(), a.begin() + min(sz(a), m));
		vl c = conv(conv(b, b), a1);
		b.resize(m);
		rep(i, 0, m) {
			ll v = (2 * b[i] - (i < sz(c) ? c[i] : 0)) % mod;
			b[i] = v < 0 ? v + mod : v;
		}
	}
	b.resize(n);
	return b;
}

vl deriv(vl a) {
	if (sz(a) <= 1) return {0};
	rep(i, 1, sz(a)) a[i - 1] = a[i] * i % mod;
	a.pop_back();
	return a;
}

vl integ(const vl& a) {
	vl b(sz(a) + 1);
	rep(i, 0, sz(a)) b[i + 1] = a[i] * modpow(i + 1, mod - 2) % mod;
	return b;
}

vl polyLog(vl a, int n) {
	a.resize(n);
	vl res = integ(conv(deriv(a), polyInv(a, n)));
	res.resize(n);
	return res;
}

vl polyExp(const vl& a, int n) {
	vl b = {1};
	while (sz(b) < n) {
		int m = sz(b) * 2;
		vl lg = polyLog(b, m);
		rep(i, 0, m) {
			ll v = ((i < sz(a) ? a[i] : 0) - lg[i] + (i == 0)) % mod;
			lg[i] = v < 0 ? v + mod : v;
		}
		b = conv(b, lg);
		b.resize(m);
	}
	b.resize(n);
	return b;
}