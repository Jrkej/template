// Time Complexity: n^2*m
// For bipartite: m*sqrt(n)
// For unit networks: m*sqrt(m)
// For networks with large nuumber of
edges : m *n ^ (2 / 3) int n;
vector<vector<int>> capacity;
vector<vector<int>> adj;
vll level, ptr;
bool bfs(int s, int t)
{
    queue<int> q;
    q.push(s);
    while (!q.empty())
    {
        int cur = q.front();
        q.pop();
        for (int next : adj[cur])
        {
            if (level[next] == -1 &&
                capacity[cur][next])
            {
                level[next] = level[cur] + 1;
                q.push(next);
            }
        }
    }
    return level[t] != -1;
}
int dfs(ll v, ll t, ll cur)
{
    if (!cur)
        return 0;
    if (v == t)
        return cur;
    for (int
             &i = ptr[v];
         i < adj[v].size(); i++)
    {
        if (level[adj[v][i]] != level[v] + 1 || capacity[v][adj[v][i]] <= 0)
            continue;
        ll tr = dfs(adj[v][i], t, min(cur, capacity[v][adj[v][i]]));
        if (!tr)
            continue;
        capacity[v][adj[v][i]] -= tr;
        capacity[adj[v][i]][v] += tr;
        return tr;
    }
    return 0;
}
int maxflow(int s, int t)
{
    int flow = 0;
    int new_flow;
    while (true)
    {
        level.assign(n, -1);
        level[s] = 0;
        if (!bfs(s, t))
            break;
        ptr.assign(n, 0);
        while (new_flow = dfs(s, t, INF))
        {
            flow += new_flow;
        }
    }
    return flow;
}