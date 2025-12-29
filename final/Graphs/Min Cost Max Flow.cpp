// for undirected edges just make the directed flag false
// Complexity: O(min(E^2 *V log V, E logV * flow))
struct MCMF
{
    struct edge
    {
        int u, v;
        ll cap, cost;
        int id;
        edge(int _u, int _v, ll _cap, ll _cost, int _id)
        {
            u = _u;
            v = _v;
            cap = _cap;
            cost = _cost;
            id = _id;
        }
    };
    int n, s, t, mxid;
    ll flow, cost;
    vector<vector<int>> g;
    vector<edge> e;
    vector<ll> d, potential,
        flow_through;
    vector<int> par;
    bool neg;
    MCMF() {}
    MCMF(int _n)
    {
        n = _n + 10;
        g.assign(n, vector<int>());
        neg = false;
        mxid = 0;
    }

    void add_edge(int u, int v, ll cap,
                  ll cost, int id = -1, bool directed = true)
    {
        if (cost < 0)
            neg = true;
        g[u].push_back(e.size());
        e.push_back(edge(u, v, cap, cost,
                         id));
        g[v].push_back(e.size());
        e.push_back(edge(v, u, 0, -cost,
                         -1));
        mxid = max(mxid, id);
        if (!directed)
            add_edge(v, u, cap,
                     cost, id + N, true);
    }
    bool dijkstra()
    {
        par.assign(n, -1);
        d.assign(n, inf);
        priority_queue<pair<ll, ll>,
                       vector<pair<ll, ll>>,
                       greater<pair<ll, ll>>>
            q;
        d[s] = 0;
        q.push(pair<ll, ll>(0, s));
        while (!q.empty())
        {
            int u = q.top().second;
            ll nw = q.top().first;
            q.pop();
            if (nw != d[u])
                continue;
            for (int i = 0; i <
                            (int)g[u].size();
                 i++)
            {
                int id = g[u][i];
                int v = e[id].v;
                ll cap = e[id].cap;
                ll w = e[id].cost +
                       potential[u] -
                       potential[v];
                if (d[u] + w < d[v] && cap > 0)
                {
                    d[v] = d[u] + w;
                    par[v] = id;
                    q.push(pair<ll,
                                ll>(d[v], v));
                }
            }
        }
        for (int i = 0; i < n; i++)
        { //
            update potential if (d[i] < inf) potential[i] += d[i];
        }
        return d[t] != inf;
    }
    ll send_flow(int v, ll cur)
    {
        if (par[v] == -1)
            return cur;
        int id = par[v];
        int u = e[id].u;
        ll w = e[id].cost;
        ll f = send_flow(u, min(cur,
                                e[id].cap));
        cost += f * w;
        e[id].cap -= f;
        e[id ^ 1].cap += f;
        return f;
    }
    // returns {maxflow, mincost}
    pair<ll, ll> solve(int _s, int _t,
                       ll goal = inf)
    {
        s = _s;
        t = _t;
        flow = 0, cost = 0;
        potential.assign(n, 0);
        if (neg)
        {
            d.assign(n, inf);
            for (int i = 0, relax = true;
                 i < n && relax; i++)
            {
                for (int u = 0; u < n;
                     u++)
                {
                    for (int k = 0; k <
                                    (int)g[u].size();
                         k++)
                    {
                        int id = g[u][k];
                        int v = e[id].v;
                        ll cap =
                               e[id].cap,
                           w =
                               e[id].cost;
                        if (d[v] > d[u] +
                                       w &&
                            cap > 0)
                        {
                            d[v] = d[u] + w;
                            relax = true;
                        }
                    }
                }
            }
            for (int i = 0; i < n; i++)
                if (d[i] < inf)
                    potential[i] = d[i];
        }
        while (flow < goal && dijkstra())
            flow += send_flow(t, goal -
                                     flow);
        flow_through.assign(mxid + 10, 0);
        for (int u = 0; u < n; u++)
        {
            for (auto v : g[u])
            {
                if (e[v].id >= 0)
                    flow_through[e[v].id] = e[v ^ 1].cap;
            }
        }
        return make_pair(flow, cost);
    }
};