/**
 * Author: Team
 * Description: Minkowski sum of two non-empty CCW convex polygons.
 * Time: O(N + M)
 */
#pragma once
#include "Point.h"

template<class P>
vector<P> minkowski(vector<P> A, vector<P> B) {
	rotate(A.begin(), min_element(all(A)), A.end());
	rotate(B.begin(), min_element(all(B)), B.end());
	int n = sz(A), m = sz(B), i = 0, j = 0;
	rep(k, 0, 2) A.push_back(A[k % n]), B.push_back(B[k % m]);
	vector<P> res;
	while (i < n || j < m) {
		res.push_back(A[i] + B[j]);
		if (i == n) ++j;
		else if (j == m) ++i;
		else {
			auto c = (A[i + 1] - A[i]).cross(B[j + 1] - B[j]);
			if (c >= 0) ++i;
			if (c <= 0) ++j;
		}
	}
	return res;
}