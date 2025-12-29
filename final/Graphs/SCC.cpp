vvll adj, adj_rev, adj_root;
vector<bool> vis;
vll parent;
vll order, component;
vll roots;
void dfs(ll u)
{
    vis[u] = 1;
    for (ll v : adj_root[u])
        if (!vis[v])
            dfs(v);
}
void dfs1(ll u)
{
    vis[u] = 1;
    for (ll v : adj[u])
        if (!vis[v])
            dfs1(v);
    order.pb(u);
}
void dfs2(ll u)
{
    vis[u] = 1;
    for (ll v : adj_rev[u])
        if (!vis[v])
            dfs2(v);
    component.pb(u);
}
int main()
{
    ll n, m;
    cin >> n >> m;
    adj.assign(n, {});
    adj_rev.assign(n, {});
    adj_root.assign(n, {});
    vis.assign(n, 0);
    parent.assign(n, 0);
    for (ll i = 0; i < m; i++)
    {
        ll u, v;
        cin >> u >> v;
        adj[u - 1].pb(v - 1);
        adj_rev[v - 1].pb(u - 1);
    }
    for (ll i = 0; i < n; i++)
        if (!vis[i])
            dfs1(i);
    reverse(order.begin(), order.end());
    vis.assign(n, 0);
    for (ll x : order)
    {
        if (!vis[x])
        {
            dfs2(x);
            ll r = component.front();
            roots.pb(r);
            for (ll y : component)
            {
                parent[y] = r;
                val[r] += k[y];
            }
            component.clear();
        }
    }
    for (ll i = 0; i < n; i++)
    {
        for (ll x : adj[i])
        {
            if (parent[x] != parent[i])
                adj_root[parent[i]].pb(parent[x]);
        }
    }
    return 0;
}