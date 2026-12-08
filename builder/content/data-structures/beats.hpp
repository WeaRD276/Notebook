// [l, r)
void beats(int v, int tl, int tr, int l, int r, const Tag& tg)
{
	if (r <= tl || tr <= l || breakCond(t[v], tg))
		return;
	if (l <= tl && tr <= r && tagCond(t[v], tg))
	{
		apply(v, tg);
		return;
	}
	push(v);
	int m = (tl + tr) / 2;
	beats(2 * v, tl, m, l, r, tg);
	beats(2 * v + 1, m, tr, l, r, tg);
	update(v);
}
// [l, r)
void beats(int l, int r, const Tag& tg)
{
	beats(1, 0, n, l, r, tg);
}
