/**
 * Author: HSE / Team
 * Description: Suffix automaton for a string of length N (at most 2N states).
 * Time: O(N \log \Sigma)
 */
#pragma once

struct SAM {
	struct State { int len = 0, link = -1; map<char, int> next; };
	vector<State> st;
	int last = 0;
	SAM(int n = 0) : st(1) { st.reserve(2 * n + 1); }
	void extend(char c) {
		int cur = sz(st); st.emplace_back();
		st[cur].len = st[last].len + 1;
		int p = last;
		for (; p != -1 && !st[p].next.count(c); p = st[p].link)
			st[p].next[c] = cur;
		if (p == -1) st[cur].link = 0;
		else {
			int q = st[p].next[c];
			if (st[p].len + 1 == st[q].len) st[cur].link = q;
			else {
				int clone = sz(st); st.push_back(st[q]);
				st[clone].len = st[p].len + 1;
				for (; p != -1 && st[p].next[c] == q; p = st[p].link)
					st[p].next[c] = clone;
				st[q].link = st[cur].link = clone;
			}
		}
		last = cur;
	}
	ll countSubstrings() {
		ll ans = 0;
		rep(i, 1, sz(st)) ans += st[i].len - st[st[i].link].len;
		return ans;
	}
};