/**
 * Description: Linear sieve. For every $i < N$: \texttt{lp[i]} is the smallest prime factor,
 * \texttt{phi[i]} and \texttt{mu[i]} are Euler's and M\"obius functions.
 * \texttt{primes} are the primes below $N$.
 * Time: O(N)
 */
int lp[N], phi[N], mu[N];
VI primes;
void sieve()
{
	phi[1] = mu[1] = 1;
	FOR(i, 2, N)
	{
		if (lp[i] == 0)
		{
			lp[i] = i;
			phi[i] = i - 1;
			mu[i] = -1;
			primes.pb(i);
		}
		for (int p : primes)
		{
			if (p > lp[i] || (ll)i * p >= N)
				break;
			lp[i * p] = p;
			phi[i * p] = phi[i] * (p == lp[i] ? p : p - 1);
			mu[i * p] = p == lp[i] ? 0 : -mu[i];
		}
	}
}
