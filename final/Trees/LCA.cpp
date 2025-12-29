// LCA algo (set N, number of nodes
numbered from 1 to N)(initiate
dfs(root,root)):
ll L=ceil(log2(N));
vll tin(N + 1), tout(N + 1);
ll timer = 0;
vector<vll> up(N + 1, vll(L + 1, 1));
vector<vll> adj(N + 1);
void initiate_LCA(ll v, ll p)
{
    if (v == p)
        up.assign(N + 1, vll(L + 1, v));
    tin[v] = ++timer;
    up[v][0] = p;
    in(1, L)
    {
        up[v][i] = up[up[v][i - 1]][i - 1];
    }
    for (auto it : adj[v])
    {
        if (it != p)
            initiate_LCA(it, v);
    }
    tout[v] = ++timer;
}
bool IsAncestorOf(ll a, ll b)
{
    return (tin[a] <= tin[b] && tout[a] >= tout[b]);
}
ll LCA(ll a, ll b)
{
    if (IsAncestorOf(a, b))
        return a;
    if (IsAncestorOf(b, a))
        return b;
    inr(L, 0)
    {
        if (!IsAncestorOf(up[a][i], b))
            a = up[a][i];
    }
    return up[a][0];
}
ll xthanc(ll v, ll x)
{
    in(0, L) if (x & (1 << i))
        v = up[v][i];
    return v;
}