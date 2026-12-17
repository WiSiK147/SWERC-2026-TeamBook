/**
 * Author: Team
 * Description: Linear basis over $F_2$ for integers up to $2^B - 1$.
 * Time: O(B)
 */
#pragma once

struct XorBasis {
	static constexpr int B = 60;
	ll b[B]{};
	int rk = 0;
	bool add(ll x) {
		for (int i = B - 1; i >= 0; --i) if (x >> i & 1) {
			if (!b[i]) { b[i] = x; ++rk; return true; }
			x ^= b[i];
		}
		return false;
	}
	ll maxXor(ll res = 0) {
		for (int i = B - 1; i >= 0; --i) res = max(res, res ^ b[i]);
		return res;
	}
};