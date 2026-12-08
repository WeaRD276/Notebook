// v - points around o, none equal to o
void rotateLine(const Pt& o, vector<Pt> v)
{
	polarSortAround(o, v);
	for (auto& p: v)
		p = p - o;
	
	int n = sz(v);
	// 0 - same direction, 1 - left, 2 - opposite direction, 3 - right
	VI where(n, 3), cnt(4, 0);
	cnt[3] = n;
	auto movePoint = [&](int k, int to)
	{
		k %= n;
		cnt[where[k]]--;
		where[k] = to;
		cnt[to]++;
	};
	
	int p1 = 0, p2 = 0, p3 = 0;
	for (int i = 0; i < n; i = p1)
	{
		p1 = max(p1, i);
		while (p1 < i + n && sgn(cross(v[i], v[p1 % n])) == 0 && sgn(dot(v[i], v[p1 % n])) > 0)
		{
			// left -> same direction
			movePoint(p1, 0);
			++p1;
		}
		p2 = max(p2, p1);
		while (p2 < i + n && sgn(cross(v[i], v[p2 % n])) > 0)
		{
			// opposite direction -> left
			movePoint(p2, 1);
			++p2;
		}
		p3 = max(p3, p2);
		while (p3 < i + n && sgn(cross(v[i], v[p3 % n])) == 0)
		{
			// right -> opposite direction
			movePoint(p3, 2);
			++p3;
		}
		
		// line through o and v[i]:
		// [i, p1) - same direction, [p1, p2) - left,
		// [p2, p3) - opposite direction, [p3, i + n) - right
		// cnt[0] + cnt[2] - on line, cnt[1] - left, cnt[3] - right
		// use the state here
		
		FOR (k, i, p1)
		{
			// same direction -> right
			movePoint(k, 3);
		}
	}
}
