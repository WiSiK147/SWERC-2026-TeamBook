/**
 * Author: Team
 * Description: DSU on tree (Sack) for offline subtree queries.
 * Time: O(N \log N)
 */
#pragma once

struct Sack {
	int n, timer = 0;
	vector<vi> adj;
	vi sub, big, tin, tout, ver;
	Sack(const vector<vi>& adj)
		: n(sz(adj)), adj(adj), sub(n, 1), big(n, -1), tin(n), tout(n), ver(n) {
		dfsSz(0, -1);
	}
	void dfsSz(int v, int p) {
		tin[v] = timer; ver[timer++] = v;
		for (int u : adj[v]) if (u != p) {
			dfsSz(u, v);
			sub[v] += sub[u];
			if (big[v] == -1 || sub[u] > sub[big[v]]) big[v] = u;
		}
		tout[v] = timer;
	}
	void add(int v, int d) { /* update global state with vertex v (d = +1 or -1) */ }
	void dfs(int v, int p, bool keep) {
		for (int u : adj[v]) if (u != p && u != big[v]) dfs(u, v, 0);
		if (big[v] != -1) dfs(big[v], v, 1);
		for (int u : adj[v]) if (u != p && u != big[v])
			rep(t, tin[u], tout[u]) add(ver[t], 1);
		add(v, 1);
		// answer queries for subtree of v here
		if (!keep) rep(t, tin[v], tout[v]) add(ver[t], -1);
	}
};