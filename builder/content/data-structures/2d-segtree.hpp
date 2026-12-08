struct SegTree2D
{
	int n, m;
	vector<vector<Node>> t;

	SegTree2D(int _n, int _m)
	{
		n = _n;
		m = _m;
		t.assign(2 * n, vector<Node>(2 * m, Node()));
	}
	SegTree2D(const vector<vector<Node>>& ar): SegTree2D(sz(ar), sz(ar[0]))
	{
		FOR (i, 0, n)
		{
			FOR (j, 0, m)
				t[i + n][j + m] = ar[i][j];
			RFOR (j, m, 1)
				t[i + n][j] = op(t[i + n][j << 1], t[i + n][(j << 1) | 1]);
		}
		RFOR (i, n, 1)
			FOR (j, 1, 2 * m)
				t[i][j] = op(t[i << 1][j], t[(i << 1) | 1][j]);
	}
	void upd(int x, int y, Node val)
	{
		x += n;
		y += m;
		t[x][y] = val;
		for (int j = y >> 1; j; j >>= 1)
			t[x][j] = op(t[x][j << 1], t[x][(j << 1) | 1]);
		for (int i = x >> 1; i; i >>= 1)
			for (int j = y; j; j >>= 1)
				t[i][j] = op(t[i << 1][j], t[(i << 1) | 1][j]);
	}
	// row node i, columns [l, r)
	Node queryRow(int i, int l, int r)
	{
		Node res;
		for (l += m, r += m; l < r; l >>= 1, r >>= 1)
		{
			if (l & 1) res = op(res, t[i][l++]);
			if (r & 1) res = op(res, t[i][--r]);
		}
		return res;
	}
	// [x1, x2) x [y1, y2)
	Node query(int x1, int y1, int x2, int y2)
	{
		Node res;
		for (x1 += n, x2 += n; x1 < x2; x1 >>= 1, x2 >>= 1)
		{
			if (x1 & 1) res = op(res, queryRow(x1++, y1, y2));
			if (x2 & 1) res = op(res, queryRow(--x2, y1, y2));
		}
		return res;
	}
};
