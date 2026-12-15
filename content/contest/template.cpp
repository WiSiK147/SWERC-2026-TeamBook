#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using vi = vector<int>;
using vll = vector<ll>;

#ifdef DEBUG
#define show(x) cerr << "L" << __LINE__ << ": " << #x << "=[" << (x) << "]\n"
#else
#define show(x) 179
#endif

constexpr int MOD = 1e9 + 7;
constexpr ll INF = 1e18;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());

template<class T, class U> bool chkmin(T& a, const U& b) { return b < a ? a = b, 1 : 0; }
template<class T, class U> bool chkmax(T& a, const U& b) { return a < b ? a = b, 1 : 0; }

void solve() {
}

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int t = 1;
	// cin >> t;
	while (t--) solve();
}