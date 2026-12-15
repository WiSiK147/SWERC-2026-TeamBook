/**
 * Author: Nikolay Kharovskiy
 * Description: Implicit treap supporting range reverse, sum and min on [l, r).
 * Time: O(\log N)
 */
#pragma once

struct Node {
	ll val, sum, mn;
	uint64_t prio;
	int sz = 1, rev = 0;
	Node *l = 0, *r = 0;
	Node(ll v) : val(v), sum(v), mn(v), prio(rnd()) {}
};
int getsz(Node* t) { return t ? t->sz : 0; }
void pull(Node* t) {
	if (!t) return;
	t->sz = 1 + getsz(t->l) + getsz(t->r);
	t->sum = t->val + (t->l ? t->l->sum : 0) + (t->r ? t->r->sum : 0);
	t->mn = min({t->val, t->l ? t->l->mn : INF, t->r ? t->r->mn : INF});
}
void push(Node* t) {
	if (!t || !t->rev) return;
	t->rev = 0;
	swap(t->l, t->r);
	if (t->l) t->l->rev ^= 1;
	if (t->r) t->r->rev ^= 1;
}
pair<Node*, Node*> split(Node* t, int k) {
	if (!t) return {0, 0};
	push(t);
	if (getsz(t->l) >= k) {
		auto [a, b] = split(t->l, k);
		t->l = b; pull(t);
		return {a, t};
	} else {
		auto [a, b] = split(t->r, k - getsz(t->l) - 1);
		t->r = a; pull(t);
		return {t, b};
	}
}
Node* merge(Node* a, Node* b) {
	if (!a || !b) return a ? a : b;
	if (a->prio < b->prio) {
		push(a); a->r = merge(a->r, b); pull(a); return a;
	} else {
		push(b); b->l = merge(a, b->l); pull(b); return b;
	}
}
// Reverse [l, r): auto [a, b] = split(t, l); auto [c, d] = split(b, r - l);
// c->rev ^= 1; t = merge(a, merge(c, d));