/**
 * Author: Nikolay Kharovskiy
 * Description: Dynamic Li Chao tree for min(k*x + b) on [L, R).
 * Time: O(\log(R - L))
 */
#pragma once

struct LiChao {
	struct Line {
		ll k = 0, b = INF;
		ll eval(ll x) const { return k * x + b; }
	};
	struct Node { Line ln; int l = -1, r = -1; };
	ll L, R;
	vector<Node> t;
	LiChao(ll L, ll R) : L(L), R(R), t(1) {}
	int add_node() { t.emplace_back(); return sz(t) - 1; }
	void add(int v, ll l, ll r, Line nw) {
		ll m = l + (r - l) / 2;
		if (nw.eval(m) < t[v].ln.eval(m)) swap(nw, t[v].ln);
		if (r - l == 1) return;
		if (nw.k > t[v].ln.k) {
			if (t[v].l == -1) t[v].l = add_node();
			add(t[v].l, l, m, nw);
		} else {
			if (t[v].r == -1) t[v].r = add_node();
			add(t[v].r, m, r, nw);
		}
	}
	ll query(int v, ll l, ll r, ll x) {
		if (v == -1) return INF;
		ll res = t[v].ln.eval(x);
		if (r - l == 1) return res;
		ll m = l + (r - l) / 2;
		return min(res, x < m ? query(t[v].l, l, m, x) : query(t[v].r, m, r, x));
	}
	void add(ll k, ll b) { add(0, L, R, {k, b}); }
	ll query(ll x) { return query(0, L, R, x); }
};