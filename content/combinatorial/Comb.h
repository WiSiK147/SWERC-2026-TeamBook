/**
 * Author: Team
 * Description: Factorials and binomial coefficients modulo MOD.
 * Time: O(N) precomputation, O(1) query
 */
#pragma once

struct Comb {
	vll f, inv;
	Comb(int n) : f(n + 1, 1), inv(n + 1, 1) {
		rep(i, 1, n + 1) f[i] = f[i - 1] * i % MOD;
		ll b = f[n], e = MOD - 2;
		for (; e; b = b * b % MOD, e >>= 1)
			if (e & 1) inv[n] = inv[n] * b % MOD;
		for (int i = n; i >= 1; --i) inv[i - 1] = inv[i] * i % MOD;
	}
	ll C(int n, int k) {
		if (k < 0 || k > n) return 0;
		return f[n] * inv[k] % MOD * inv[n - k] % MOD;
	}
};