struct dsu
{
    vll parent;
    vll size;
    vvll child;
    void make_set(ll v)
    {
        parent[v] = v;
        size[v] = 1;
        child[v].pb(v);
    }
    void init(ll n)
    {
        parent.resize(n);
        size.resize(n);
        child.resize(n);
        for (ll i = 0; i < n; i++)
            make_set(i);
    }
    ll find_set(ll v)
    {
        if (v == parent[v])
            return v;
        return parent[v] =
                   find_set(parent[v]);
    }
    void union_sets(int a, int b)
    {
        a = find_set(a);
        b = find_set(b);
        if (a != b)
        {
            if (size[a] < size[b])
                swap(a, b);
            parent[b] = a;
            size[a] += size[b];
        }
    }
};