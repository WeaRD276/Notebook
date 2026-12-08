// Returns minimum x > k for which (a ^ x) % m = b % m, a and m are coprime.
ll disLog(ll a, ll b, ll m, ll k)
{
	ll n = sqrtl(m) + 1;
	ll an = binPow(a, n, m);
	unordered_map<ll, ll> vals;
	for (ll q = 0, cur = b % m; q <= n; ++q)
	{
		vals[cur] = q;
		cur = cur * a % m;
	}
	for (ll p = 1, cur = binPow(a, k + 1, m); p <= n; ++p)
	{
		cur = cur * an % m;
		if (vals.count(cur))
		{
			return k + 1 + n * p - vals[cur];
		}
	}
	return -1;
}
