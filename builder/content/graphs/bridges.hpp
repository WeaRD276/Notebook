void dfs(int v, int p = -1) 
{
    vis[v] = true;
    tin[v] = mtin[v] = timer++;
    bool parent_skipped = false;
    for (int to: g[v]) 
    {
        if (to == p && !parent_skipped) 
        {
            parent_skipped = true;
            continue;
        }
        if (vis[to]) 
            mtin[v] = min(mtin[v], tin[to]);
        else 
        {
            dfs(to, v);
            mtin[v] = min(mtin[v], mtin[to]);
            if (mtin[to] > tin[v])
            {
				// v - to is a bridge
			}
        }
    }
}
