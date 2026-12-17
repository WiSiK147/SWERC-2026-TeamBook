/**
 * Author: Team
 * Description: Persistent segment tree (point add, range sum on [l, r),
 * and k-th order statistic between versions vl and vr).
 * Time: O(\log N)
 */
#pragma once

struct PST {
	struct Node { int l = 0, r = 0; ll sum = 0; };
	int n;
	vector<Node> t;
	PST(int n, int q = 0) : n(n), t(1) { t.reserve(4 * n + 20 * q); }
	int clone(int v) { t.push_back(t[v]); return sz(t) - 1; }
	int build(int l, int r, const vll& a) {
		int v = clone(0);
		if (l + 1 == r) { t[v].sum = a[l]; return v; }
		int m = (l + r) / 2;
		int nl = build(l, m, a), nr = build(m, r, a);
		t[v].l = nl; t[v].r = nr;
		t[v].sum = t[nl].sum + t[nr].sum;
		return v;
	}
	int upd(int v, int l, int r, int pos, ll val) {
		v = clone(v);
		if (l + 1 == r) { t[v].sum += val; return v; }
		int m = (l + r) / 2;
		if (pos < m) { int nl = upd(t[v].l, l, m, pos, val); t[v].l = nl; }
		else { int nr = upd(t[v].r, m, r, pos, val); t[v].r = nr; }
		t[v].sum = t[t[v].l].sum + t[t[v].r].sum;
		return v;
	}
	ll qry(int v, int l, int r, int ql, int qr) {
		if (!v || l >= qr || r <= ql) return 0;
		if (ql <= l && r <= qr) return t[v].sum;
		int m = (l + r) / 2;
		return qry(t[v].l, l, m, ql, qr) + qry(t[v].r, m, r, ql, qr);
	}
	int kth(int vl, int vr, int l, int r, ll k) {
		if (l + 1 == r) return l;
		int m = (l + r) / 2;
		ll cnt = t[t[vr].l].sum - t[t[vl].l].sum;
		return k < cnt ? kth(t[vl].l, t[vr].l, l, m, k)
		               : kth(t[vl].r, t[vr].r, m, r, k - cnt);
	}
};