/**
 * Author: HSE / Team
 * Description: Subset convolution $c[S] = \sum_{A \sqcup B = S} a[A] b[B] mod MOD$.
 * Sizes of a and b must be $2^n$.
 * Time: O(n^2 2^n)
 */
#pragma once

vll subsetConv(const vll& a, const vll& b) {
	int N = sz(a), n = __builtin_ctz(N);
	vector<vll> fa(n + 1, vll(N)), fb = fa, fc = fa;
	rep(s, 0, N) {
		int k = __builtin_popcount(s);
		fa[k][s] = a[s] % MOD;
		fb[k][s] = b[s] % MOD;
	}
	auto zeta = [&](vector<vll>& f, int sgn) {
		rep(k, 0, n + 1) rep(i, 0, n) rep(s, 0, N)
			if (s & (1 << i)) {
				f[k][s] += sgn * f[k][s ^ (1 << i)];
				if (f[k][s] >= MOD) f[k][s] -= MOD;
				if (f[k][s] < 0) f[k][s] += MOD;
			}
	};
	zeta(fa, 1); zeta(fb, 1);
	rep(s, 0, N) rep(j, 0, n + 1) rep(k, j, n + 1)
		fc[k][s] = (fc[k][s] + fa[j][s] * fb[k - j][s]) % MOD;
	zeta(fc, -1);
	vll c(N);
	rep(s, 0, N) c[s] = fc[__builtin_popcount(s)][s];
	return c;
}