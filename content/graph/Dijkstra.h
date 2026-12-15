/**
 * Author: Nikolay Kharovskiy
 * Description: Shortest paths from s in graph with non-negative weights.
 * Time: O(E \log V)
 */
#pragma once

vll dijkstra(int s, const vector<vector<pair<int, ll>>>& g) {
	vll d(sz(g), INF);
	priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
	pq.push({d[s] = 0, s});
	while (!pq.empty()) {
		auto [dv, v] = pq.top(); pq.pop();
		if (dv != d[v]) continue;
		for (auto [to, w] : g[v])
			if (chkmin(d[to], dv + w)) pq.push({d[to], to});
	}
	return d;
}