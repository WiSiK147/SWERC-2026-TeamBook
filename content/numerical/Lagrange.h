/**
 * Author: Team
 * Description: Evaluates polynomial of degree < n given at x = 0, 1, ..., n-1
 * at an arbitrary point x modulo prime mod.
 * Time: O(n)
 */
#pragma once
#include "../number-theory/ModPow.h"

ll lagrange(const vll& y, ll x) {
	int n = sz(y);
	x %= mod;
	if (x < 0) x += mod;
	if (x < n) return (y[x] % mod + mod) % mod;
	vll pref(n, 1), suf(n, 1), ifac(n, 1);
	rep(i, 1, n) pref[i] = pref[i - 1] * (x - i + 1) % mod;
	for (int i = n - 2; i >= 0; --i) suf[i] = suf[i + 1] * (x - i - 1) % mod;
	ll f = 1;
	rep(i, 2, n) f = f * i % mod;
	ifac[n - 1] = modpow(f, mod - 2);
	for (int i = n - 2; i >= 0; --i) ifac[i] = ifac[i + 1] * (i + 1) % mod;
	ll ans = 0;
	rep(i, 0, n) {
		ll num = pref[i] * suf[i] % mod * ifac[i] % mod * ifac[n - 1 - i] % mod;
		ll term = (y[i] % mod + mod) * num % mod;
		ans = ((n - 1 - i) & 1) ? (ans - term + mod) % mod : (ans + term) % mod;
	}
	return ans;
}