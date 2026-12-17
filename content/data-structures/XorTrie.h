/**
 * Author: Team
 * Description: Binary trie for max/min XOR queries with insert and erase.
 * For minXor(x), use $((1LL << B) - 1) ^ maxXor(x ^ ((1LL << B) - 1))$ when B = 30 and 0 <= x < (1<<30).
 * Time: O(B)
 */
#pragma once

struct XorTrie {
	static constexpr int B = 30;
	vector<array<int, 2>> nxt;
	vi cnt;
	XorTrie() : nxt(1, {-1, -1}), cnt(1, 0) {}
	void add(ll x, int d = 1) {
		int v = 0;
		cnt[v] += d;
		for (int b = B - 1; b >= 0; --b) {
			int c = (x >> b) & 1;
			if (nxt[v][c] == -1) {
				nxt[v][c] = sz(nxt);
				nxt.push_back({-1, -1});
				cnt.push_back(0);
			}
			v = nxt[v][c];
			cnt[v] += d;
		}
	}
	ll maxXor(ll x) {
		if (!cnt[0]) return -1;
		int v = 0; ll res = 0;
		for (int b = B - 1; b >= 0; --b) {
			int c = (x >> b) & 1, to = nxt[v][c ^ 1];
			if (to != -1 && cnt[to] > 0) res |= (1LL << b), v = to;
			else v = nxt[v][c];
		}
		return res;
	}
};