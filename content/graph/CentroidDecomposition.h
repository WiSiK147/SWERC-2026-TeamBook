/**
 * Author: Team
 * Description: Centroid decomposition of a tree. Builds centroid parent array par
 * and provides hook inside build(v, p) to process paths through centroid c.
 * Time: O(N \log N)
 */
#pragma once

struct Centroid {
	int n;
	vector<vi> adj;
	vi sub, rem, par;
	Centroid(const vector<vi>& adj) : n(sz(adj)), adj(adj), sub(n), rem(n), par(n, -1) {}
	int dfsSz(int v, int p) {
		sub[v] = 1;
		for (int u : adj[v]) if (u != p && !rem[u]) sub[v] += dfsSz(u, v);
		return sub[v];
	}
	int findCent(int v, int p, int tot) {
		for (int u : adj[v]) if (u != p && !rem[u] && sub[u] * 2 > tot)
			return findCent(u, v, tot);
		return v;
	}
	void build(int v = 0, int p = -1) {
		int c = findCent(v, -1, dfsSz(v, -1));
		rem[c] = 1; par[c] = p;
		// solve paths passing through c (ignore neighbors with rem[u] == 1)
		for (int u : adj[c]) if (!rem[u]) build(u, c);
	}
};