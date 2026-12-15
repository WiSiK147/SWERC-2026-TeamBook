/**
 * Author: Nikolay Kharovskiy
 * Description: Recursive segment tree on 4*N with lazy propagation (range add, range max).
 * Time: O(\log N)
 */
#pragma once

struct SegTree {
	struct Node { ll mx = -INF; };
	int n;
	vll lz;
	vector<Node> t;
	SegTree(int n) : n(n), lz(4 * n), t(4 * n) {}
	Node merge(Node a, Node b) { return {max(a.mx, b.mx)}; }
	void apply(int v, ll x) { t[v].mx += x; lz[v] += x; }
	void push(int v) {
		if (!lz[v]) return;
		apply(v * 2 + 1, lz[v]);
		apply(v * 2 + 2, lz[v]);
		lz[v] = 0;
	}
	void build(int v, int l, int r, const vll& a) {
		if (l + 1 == r) { t[v] = {a[l]}; return; }
		int m = (l + r) / 2;
		build(v * 2 + 1, l, m, a);
		build(v * 2 + 2, m, r, a);
		t[v] = merge(t[v * 2 + 1], t[v * 2 + 2]);
	}
	void upd(int v, int l, int r, int ql, int qr, ll x) {
		if (l >= qr || r <= ql) return;
		if (ql <= l && r <= qr) { apply(v, x); return; }
		push(v);
		int m = (l + r) / 2;
		upd(v * 2 + 1, l, m, ql, qr, x);
		upd(v * 2 + 2, m, r, ql, qr, x);
		t[v] = merge(t[v * 2 + 1], t[v * 2 + 2]);
	}
	Node qry(int v, int l, int r, int ql, int qr) {
		if (l >= qr || r <= ql) return Node();
		if (ql <= l && r <= qr) return t[v];
		push(v);
		int m = (l + r) / 2;
		return merge(qry(v * 2 + 1, l, m, ql, qr), qry(v * 2 + 2, m, r, ql, qr));
	}
};