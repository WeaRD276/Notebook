// Example: sum on range, add on range
struct Node
{
	ll sum = 0;
	int len = 0;
};

struct Tag
{
	ll add = 0;
};

Node op(const Node& l, const Node& r)
{
	return {l.sum + r.sum, l.len + r.len};
}

Node act(const Node& v, const Tag& tg)
{
	return {v.sum + tg.add * v.len, v.len};
}

Tag compose(const Tag& a, const Tag& b)
{
	return {a.add + b.add};
}
// leaves must have len = 1
// LazySegTree st(vector<Node>(n, {0, 1}));
// st.upd(l, r, {x});
// st.query(l, r).sum;
