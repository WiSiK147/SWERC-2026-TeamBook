/**
 * Author: NRU HSE
 * Description: Intersection of half-planes (left of directed segment $p \to q$).
 * Add large bounding box $[-C, C]^2$ before calling!
 * Time: O(N \log N)
 */
#pragma once
#include "Point.h"
#include "lineIntersection.h"

using P = Point<double>;
struct HalfPlane {
	P p, pq;
	double ang;
	HalfPlane(P a, P b) : p(a), pq(b - a), ang(atan2(pq.y, pq.x)) {}
	bool out(P r) const { return pq.cross(r - p) < -1e-9; }
	bool operator<(const HalfPlane& o) const { return ang < o.ang; }
};

vector<P> halfPlaneIntersection(vector<HalfPlane> H) {
	sort(all(H));
	deque<HalfPlane> dq;
	auto isect = [](HalfPlane a, HalfPlane b) {
		return lineInter(a.p, a.p + a.pq, b.p, b.p + b.pq).second;
	};
	for (auto& h : H) {
		while (sz(dq) > 1 && h.out(isect(dq.back(), dq[sz(dq) - 2]))) dq.pop_back();
		while (sz(dq) > 1 && h.out(isect(dq[0], dq[1]))) dq.pop_front();
		if (!dq.empty() && abs(h.pq.cross(dq.back().pq)) < 1e-9) {
			if (h.pq.dot(dq.back().pq) < 0) return {};
			if (h.out(dq.back().p)) dq.pop_back();
			else continue;
		}
		dq.push_back(h);
	}
	while (sz(dq) > 2 && dq[0].out(isect(dq.back(), dq[sz(dq) - 2]))) dq.pop_back();
	if (sz(dq) < 3) return {};
	vector<P> res(sz(dq));
	rep(i, 0, sz(dq)) res[i] = isect(dq[i], dq[(i + 1) % sz(dq)]);
	return res;
}