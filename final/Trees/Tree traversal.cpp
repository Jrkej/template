// Trees
vector<vll> children; // children of each
node
    vll parent;    // parent od each node
vector<vll> ances; // 2^ith ancestors of
each node
    vll level; // distance from root of each
node
    vll val; // spare vector
void treeinit(ll n)
{
    // Initialisation of tree structures
    // 1-indexed
    ll k = log2(n) + 1;
    children.assign(n + 1, vll(0));
    parent.assign(n + 1, -1);
    ances.assign(n + 1, vll(k, -1));
    level.assign(n + 1, 0);
    val.assign(n + 1, 0);
}
void Traversal(ll node)
{
    // Traversing trees
    for (auto x : children[node])
    {
        if (x == parent[node])
            continue;
        parent[x] = node;
        // add function here for Pre Order
        Traversal(x);
        // add function here for Post
        Order
    }
}
void buildances(ll node)
{
    // Build data structure for finding
    kth ancestor
        // ances[node][i] = 2^ith ancestor
        of node
            ll height = ances[0].size();
    ances[node][0] = parent[node];
    for (ll i = 1; i < height; i++)
    {
        if (ances[node][i - 1] != -1)
        {
ances[node][i]=ances[ances[node][i-1]][
        }
    }
    for (auto x : children[node])
    {
        if (x == parent[node])
            continue;
        parent[x] = node;
        buildances(x);
    }
}
ll findances(ll node, ll k)
{
    // Returns kth ancestor of node
    ll height = ances[0].size();
    ll anc = node;
    for (ll i = 0; i < height; i++)
    {
        if (anc == -1)
            break;
        if (k & 1)
            anc = ances[anc][i];
        k >>= 1;
    }
    return anc;
}
ll lca(ll a, ll b)
{
    // Returns lowest common ancestor of
    a and b
        ll height = ances[0].size();
    if (level[a] > level[b])
        swap(a, b);
    if (level[b] != level[a])
        b = findances(b, level[b] - level[a]);
    for (ll i = height - 1; i >= 0; i--)
    {
        if (ances[a][i] != ances[b][i])
        {
            a = ances[a][i];
            b = ances[b][i];
        }
    }
    if (a != b)
        return ances[a][0];
    else
        return a;
}