/**
 * Description: Computes one layer $dp_j = \min_{k < j} (prv_k + C(k, j))$
 * if the optimal $k$ does not decrease when $j$ grows, e.g. if
 * $C(a, c) + C(b, d) \le C(a, d) + C(b, c)$ for all $a \le b \le c \le d$.
 * Unreachable states must be \texttt{LINF}.
 * Time: O(n \log n) calls of $C$ per layer.
 */
template<typename F>
VL dncLayer(const VL& prv, const F& C)
{
	int n = sz(prv);
	VL dp(n, LINF);
	function<void(int, int, int, int)> solve = [&](int l, int r, int optL, int optR)
	{
		if (l > r)
			return;
		int m = (l + r) / 2, opt = optL;
		FOR(k, optL, min(m, optR + 1))
		{
			if (prv[k] == LINF)
				continue;
			ll val = prv[k] + C(k, m);
			if (val < dp[m])
			{
				dp[m] = val;
				opt = k;
			}
		}
		solve(l, m - 1, optL, opt);
		solve(m + 1, r, opt, optR);
	};
	solve(0, n - 1, 0, n - 1);
	return dp;
}
