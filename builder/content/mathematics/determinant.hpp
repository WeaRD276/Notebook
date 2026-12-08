/**
 * Description: Determinant of a square matrix modulo a prime \texttt{MOD}.
 * Time: O(n^3)
 */
int det(vector<VI> a)
{
	int n = sz(a), res = 1;
	FOR(i, 0, n)
	{
		int p = i;
		while (p < n && a[p][i] == 0)
			p++;
		if (p == n)
			return 0;
		if (p != i)
		{
			swap(a[p], a[i]);
			res = sub(0, res);
		}
		res = mult(res, a[i][i]);
		int iv = binPow(a[i][i], MOD - 2);
		FOR(j, i + 1, n)
		{
			int c = mult(a[j][i], iv);
			FOR(k, i, n)
				updSub(a[j][k], mult(c, a[i][k]));
		}
	}
	return res;
}
