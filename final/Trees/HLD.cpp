struct HLD
{
    vll parent, depth, heavy, head, pos;
    ll cur_pos;
    LazysegTree tr;
    ll dfs(ll v, vvll const &adj)
    {
        ll size = 1;
        ll max_c_size = 0;
        for (ll c : adj[v])
        {
            if (c != parent[v])
            {
                parent[c] = v, depth[c] =
                                   depth[v] + 1;
                ll c_size = dfs(c, adj);
                size += c_size;
                if (c_size > max_c_size)
                    max_c_size = c_size,
                    heavy[v] = c;
            }
        }
        return size;
    }
    void decompose(ll v, ll h, vvll const &adj)
    {
        head[v] = h, pos[v] = cur_pos++;
        if (heavy[v] != -1)
            decompose(heavy[v], h, adj);
        for (ll c : adj[v])
        {
            if (c != parent[v] && c !=
                                      heavy[v])
                decompose(c, c, adj);
        }
    }
    void init(vvll const &adj, vll &a)
    {
        ll n = adj.size();
        parent = vll(n);
        depth = vll(n);
        heavy = vll(n, -1);
        head = vll(n);
        pos = vll(n);
        cur_pos = 0;
        dfs(0, adj);
        decompose(0, 0, adj);
        vll v(n);
        for (ll i = 0; i < n; i++)
            v[pos[i]] = a[i];
        // build segtree with n and v
        tr.init(n, v);
    }
    void modify(ll a, ll b)
    {
        for (; head[a] != head[b]; b =
                                       parent[head[b]])
        {
            if (depth[head[a]] >
                depth[head[b]])
                swap(a, b);
            tr.modify(pos[head[b]],
                      pos[b]);
        }
        if (depth[a] > depth[b])
            swap(a, b);
        tr.modify(pos[a], pos[b]);
    }
    bool find(ll a, ll b)
    {
        node res;
        for (; head[a] != head[b]; b =
                                       parent[head[b]])
        {
            if (depth[head[a]] >
                depth[head[b]])
                swap(a, b);
            trace(pos[head[b]], pos[b]);
            node cur_heavy_path =
                tr.find(pos[head[b]],
                        pos[b]);
            res = merge(res,
                        cur_heavy_path);
        }
        if (depth[a] > depth[b])
            swap(a, b);
        node last_heavy_path =
            tr.find(pos[a], pos[b]);
        res = merge(res, last_heavy_path);
        return (res.sum == 0 && res.mn >=
                                    0);
    }
};