/**
 * Description: Convolution modulo any $m < 2^{31}$ with complex FFT.
 * Inputs must be in $[0, m)$. Exact for $m \approx 10^9$ if the result size is $\le 10^6$,
 * and for $m < 2^{31}$ if it is $\le 5 \cdot 10^5$.
 * Time: O(n \log n)
 */
typedef complex<db> com;
void fft(vector<com>& a)
{
	int n = sz(a), lg = __builtin_ctz(n);
	static vector<complex<long double>> rl(2, 1);
	static vector<com> rt(2, 1);
	for (static int k = 2; k < n; k *= 2)
	{
		rl.resize(n);
		rt.resize(n);
		auto w = polar(1.0L, acosl(-1) / k);
		FOR(i, k, 2 * k)
			rt[i] = rl[i] = i & 1 ? rl[i / 2] * w : rl[i / 2];
	}
	VI rev(n);
	FOR(i, 0, n)
	{
		rev[i] = (rev[i / 2] | (i & 1) << lg) / 2;
		if (i < rev[i])
			swap(a[i], a[rev[i]]);
	}
	for (int k = 1; k < n; k *= 2)
		for (int i = 0; i < n; i += 2 * k)
			FOR(j, 0, k)
			{
				com z = rt[j + k] * a[i + j + k];
				a[i + j + k] = a[i + j] - z;
				a[i + j] += z;
			}
}
VL multMod(const VL& a, const VL& b, ll m)
{
	if (a.empty() || b.empty())
		return {};
	VL res(sz(a) + sz(b) - 1);
	int n = 1, cut = sqrt(m);
	while (n < sz(res))
		n *= 2;
	vector<com> l(n), r(n), outL(n), outS(n);
	FOR(i, 0, sz(a))
		l[i] = com(a[i] / cut, a[i] % cut);
	FOR(i, 0, sz(b))
		r[i] = com(b[i] / cut, b[i] % cut);
	fft(l);
	fft(r);
	FOR(i, 0, n)
	{
		int j = -i & (n - 1);
		outL[j] = (l[i] + conj(l[j])) * r[i] / (2.0 * n);
		outS[j] = (l[i] - conj(l[j])) * r[i] / (2.0 * n) / com(0, 1);
	}
	fft(outL);
	fft(outS);
	FOR(i, 0, sz(res))
	{
		ll av = llround(real(outL[i])) % m;
		ll bv = (llround(imag(outL[i])) + llround(real(outS[i]))) % m;
		ll cv = llround(imag(outS[i])) % m;
		res[i] = ((av * cut + bv) % m * cut + cv) % m;
	}
	return res;
}
