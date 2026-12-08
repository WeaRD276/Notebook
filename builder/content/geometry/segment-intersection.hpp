// Returns the common points of segments [ab] and [cd]:
// none, one point, or both ends of the common segment
vector<Pt> segInter(const Pt& a, const Pt& b, const Pt& c, const Pt& d)
{
	if (properInter(a, b, c, d))
	{
		db oa = orient(c, d, a), ob = orient(c, d, b);
		return {(a * ob - b * oa) / (ob - oa)};
	}
	vector<Pt> cand, res;
	if (onSegment(c, d, a))
		cand.pb(a);
	if (onSegment(c, d, b))
		cand.pb(b);
	if (onSegment(a, b, c))
		cand.pb(c);
	if (onSegment(a, b, d))
		cand.pb(d);
	for (const Pt& p : cand)
	{
		bool isNew = true;
		for (const Pt& q : res)
			isNew &= sgn(abs(p - q)) != 0;
		if (isNew)
			res.pb(p);
	}
	return res;
}
