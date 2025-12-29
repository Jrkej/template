// jrke's special
#include <bits/stdc++.h>
#include <cmath>
#include <ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>

using namespace __gnu_pbds;
using namespace std;

#define ll long long
typedef unsigned long long ull;
#define ordered_set tree<long long, null_type,less_equal<long long>, rb_tree_tag,tree_order_statistics_node_update>
#define ordered_set_pair tree<pair<long long, long long>, null_type,less_equal<pair<long, long>>, rb_tree_tag,tree_order_statistics_node_update>
// Debugging Macros (use these to print variables quickly for debugging)
#define debug(x) cerr << #x << " = " << (x) << endl
#define debugvec(v) cerr << #v << " = "; for (const auto &e : (v)) cerr << e << " "; cerr << endl
// Input Macros
#define read(x) cin >> x
#define readvec(v) for (auto &e : (v)) cin >> e
// Output Macros
#define print(x) cout <<  (x) << endl
#define printvec(v) for (auto &e : (v)) cout << e << " "; cout << endl

const long long LIMIT = 1e9;
const long long MOD = 1e9+7;
const long long INF = 1e18;
const long long NINF = -1e17;

//unordered_map -> O(1), worst - O(n)
//ordered_map -> O(log(n)) -> map

//definition
void solveTest();

// Basic arithmetic
inline long long modadd(long long a, long long b, const long long m = MOD) { return (a%m + b%m) % m; }
inline long long modsub(long long a, long long b, const long long m = MOD) { return (a%m - b%m + m) % m; }
ull modmul(ull a, ull b, ull M = MOD) {
    ll ret = a * b - M * ull(1.L / M * a * b);
    return ret + M * (ret < 0) - M * (ret >= (ll)M);
}
ull modpow(ull b, ull e, ull mod = MOD) {
    ull ans = 1;
    for (; e; b = modmul(b, b, mod), e /= 2)
        if (e & 1) ans = modmul(ans, b, mod);
    return ans;
}

// Function to calculate the Deaarangement of a number n
inline long long dearrangement(const long long n, const bool mod = false) {

    // Base cases
    if (n == 1) return 0;
    if (n == 2) return 1;

    long prev2 = 0;
    long long prev1 = 1;

    // Calculate derangements using the optimized
    // space approach
    for (long long i = 3; i <= n; i++) {
        long long curr = (i - 1) * (prev1 + prev2);
        prev2 = prev1;
        prev1 = mod?curr % MOD:curr;
    }

    return prev1;
}

// Sum of vector long long, options -> mod=true/false, m=modulus
inline long long sum(const vector<ll>& vec, const bool mod = false, const ll m = MOD) {
    long long result = 0;

    for (const long long& a: vec) {
        result += a;
        if (mod) result %= m;
    }

    return result;
}

// Sum of vector int, options -> mod=true/false, m=modulus
inline int sum(const vector<int>& vec, const bool mod = false, const ll m = MOD) {
    int result = 0;

    for (const int& a: vec) {
        result += a;
        if (mod) result %= m;
    }

    return result;
}

// Function to check if a number n is prime using Miller-Rabin
bool isPrime(ull n) {
    if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
    ull A[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022},
        s = __builtin_ctzll(n-1), d = n >> s;
    for (ull a : A) {   // ^ count trailing zeroes
        ull p = modpow(a%n, d, n), i = s;
        while (p != 1 && p != n - 1 && a % n && i--)
            p = modmul(p, p, n);
        if (p != n-1 && i != s) return 0;
    }
    return 1;
}
// Pollard's rho algorithm for integer factorization(returns a non-trivial factor of n, not necessarily prime)
ull pollard(ull n) {
    ull x = 0, y = 0, t = 30, prd = 2, i = 1, q;
    auto f = [&](ull x) { return modmul(x, x, n) + i; };
    while (t++ % 40 || __gcd(prd, n) == 1) {
        if (x == y) x = ++i, y = f(x);
        if ((q = modmul(prd, max(x,y) - min(x,y), n))) prd = q;
        x = f(x), y = f(f(y));
    }
    return __gcd(prd, n);
}

// Function to return the nth root of a number(integral part)
ll getRoot(ll x, ll y) {
    ll l = 0;
    ll h = x;
    ll ans = 0;
    while (l <= h) {
        ll m = l + (h - l) / 2;
        if (pow(m, y) <= x) {
            ans = m;
            l = m + 1;
        } else {
            h = m - 1;
        }
    }
    return ans;
}

// Function to multiply two 2x2 matrices A and B, and store the result in A
void matrixMultiply(long long A[2][2], long long B[2][2], const bool mod = false) {
    long long x = A[0][0] * B[0][0] + A[0][1] * B[1][0];
    long long y = A[0][0] * B[0][1] + A[0][1] * B[1][1];
    long long z = A[1][0] * B[0][0] + A[1][1] * B[1][0];
    long long w = A[1][0] * B[0][1] + A[1][1] * B[1][1];

    if (mod) {
        x %= MOD;
        y %= MOD;
        z %= MOD;
        w %= MOD;
    }

    A[0][0] = x;
    A[0][1] = y;
    A[1][0] = z;
    A[1][1] = w;

}

// Function to raise the matrix to the power of n using exponentiation by squaring
void matrixPower(long long F[2][2], long long n, const bool mod = false) {
    if (n == 0 || n == 1) return;

    long long M[2][2] = {{1, 1}, {1, 0}};

    matrixPower(F, n / 2, mod);
    matrixMultiply(F, F, mod);

    if (n % 2 != 0) {
        matrixMultiply(F, M, mod);
    }
}

// Function to return the nth Fibonacci number
long long fibonacci(long long n, const bool mod = false) {
    if (n == 0) return 0;
    if (n == 1) return 1;

    long long F[2][2] = {{1, 1}, {1, 0}};
    matrixPower(F, n - 1, mod);

    return F[0][0]; // F[0][0] will hold F(n)
}

long long extendedGCD(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long gcd = extendedGCD(b, a % b, x1, y1); // Recursive call
    x = y1;
    y = x1 - (a / b) * y1;
    return gcd;
}

// Optimized function to calculate modular inverse
long long modinv(long long a, long long  m = MOD) {
    if (isPrime(m)) return modpow(a, m - 2, m);

    long long x, y;

    // Modular inverse exists only if gcd(a, m) == 1
    if (extendedGCD(a, m, x, y) != 1) return -1;

    // x might be negative, so take it modulo m
    return (x % m + m) % m;
}

// Function to solve the Diophantine equation ax + by = c
bool solveDiophantine(long long a, long long b, long long c, long long &x, long long &y) {
    long long gcd = extendedGCD(a, b, x, y);

    // Check if the equation has a solution
    if (c % gcd != 0) {
        return false;  // No solution exists
    }

    // Multiply x and y by c / gcd to get the particular solution
    x *= c / gcd;
    y *= c / gcd;

    // The general solution is:
    // x = x0 + (b / gcd) * t
    // y = y0 - (a / gcd) * t
    return true; // Solution found
}

//returns prefix array
vector<long long> prefixArr(const vector<long long>& arr) {
    vector<long long> pref;

    pref.push_back(0);

    for (int i = 0; i < arr.size(); i++) {
        pref.push_back(arr[i] + pref[i]);
    }

    return pref;
}

//returns suffix array
vector<long long> suffixArr(const vector<long long>& arr) {
    vector<long long> suff;

    suff.push_back(0);

    for (int i = 0; i < arr.size(); i++) {
        suff.push_back(arr[arr.size() - i - 1] + suff[i]);
    }

    return suff;
}

//returns C = AxB matrix multiplication
vector<vector<ll>> matmul(vector<vector<ll>> &A, vector<vector<ll>> &B, bool ring = true) {
    vector<vector<ll>> C(A.size(), vector<ll>(B[0].size(), 0));
    for (int i = 0; i < A.size(); i++) {
        for (int j = 0; j < B[0].size(); j++) {
            C[i][j] = 0;
            for (int k = 0; k < B.size(); k++) {
                C[i][j] += A[i][k] * B[k][j];
                if (ring) C[i][j] %= MOD;
            }
        }
    }
    return C;
}

//returns matrix exponentiation
vector<vector<ll>> matpow(vector<vector<ll>> A, ll pow, bool ring = true) {
    vector<vector<ll>> C(A.size(), vector<ll>(A[0].size(), 0));
    for (int i = 0; i < A.size(); i++) C[i][i] = 1;
    while (pow) {
        if (pow & 1) C = matmul(A, C, ring);
        pow >>= 1;
        A = matmul(A, A);
    }
    return C;
}

// Sparse Table
template <typename T>
struct sparseTable {
    vector<vector<T>> table;
    int n;

    bool idempotent = true;
    T IDENTITY = INF;

    T func(const T &a, const T &b) {
        return min(a, b);
        // Check if the function is correct, for example for gcd it should be __gcd(a, b)
        // And non commutative functions, for example subtraction, should be handled separately
        // Overlapping subproblems should be handled(Segtrees are better in this case)
    }

    sparseTable(const vector<T>& arr) {

        n = arr.size();
        table.resize(n);

        for (int i = 0; i < n; i++) table[i].push_back(arr[i]);

        int pow2 = 0;

        while ((1<<pow2) <= n) {
            for (int i = 0; i + 2 * (1<<pow2) < n; i++) table[i].push_back(func(table[i][pow2], table[i + (1<<pow2)][pow2]));
            pow2 += 1;
        }
    }

    T query(const int l, const int r) {
        if (l > r) return IDENTITY;
        if (l == r) return table[l][0];

        int pow2 = __builtin_clz(1) - __builtin_clz(r - l + 1);
        return idempotent? func(table[l][pow2], table[r - (1 << pow2) + 1][pow2]): func(table[l][pow2], query(l + (1<<pow2), r));
    }
};

// segmentTreeBasic
template <typename T>
struct segmentTreeBasic {
    vector<T> segtree;
    //vector<T> lazy;
    //Manipulate the lazy array if you want to implement lazy propagation

    int n;
    T IDENTITY;

    T func(const T &a, const T &b) {
        return min(a, b);
        // Check if the function is correct, for example for gcd it should be __gcd(a, b)
        // And non commutative functions, for example subtraction, should be handled separately
        // Overlapping subproblems should be handled(Segtrees are better in this case)
    }

    segmentTreeBasic(const int size, const T iden = INF) {
        IDENTITY = iden;
        n = size;

        segtree.assign(4 * n, IDENTITY);
        //lazy.resize(4 * n);
    }

    segmentTreeBasic(const vector<T> &arr, const T iden = INF) {

        IDENTITY = iden;
        n = arr.size();

        segtree.resize(4 * n);
        //lazy.resize(4 * n);

        build(1, 0, n - 1, arr);
    }

    void build(int v, int l, int r, const vector<T> &arr) {
        if (l == r) {
            segtree[v] = arr[l];
        } else {
            int m = (l + r) / 2;
            build(2 * v, l, m, arr);
            build(2 * v + 1, m + 1, r, arr);
            segtree[v] = func(segtree[2 * v], segtree[2 * v + 1]);
        }
    }

    T pointQuery(int pos, int l = -1, int r = -1, int v = 1) {
        if (v == 1 && l == -1 && r == -1) {
            l = 0;
            r = n - 1;
        }
        if (l == r) {
            //return segtree[v] + lazy[v];
            return segtree[v];
        }
        int m = (l + r) / 2;
        if (pos <= m) {
            //return pointQuery(pos, l, m, 2 * v) + lazy[v];
            return pointQuery(pos, l, m, 2 * v);
        } else {
            //return pointQuery(pos, m + 1, r, 2 * v + 1) + lazy[v];
            return pointQuery(pos, m + 1, r, 2 * v + 1);
        }
    }

    void pointUpdate(int v, int l, int r, int pos, T new_val) {
        if (l == r) {
            segtree[v] = new_val;
        } else {
            int m = (l + r) / 2;
            if (pos <= m) {
                pointUpdate(2 * v, l, m, pos, new_val);
            } else {
                pointUpdate(2 * v + 1, m + 1, r, pos, new_val);
            }
            segtree[v] = func(segtree[2 * v], segtree[2 * v + 1]);
        }
    }

    T rangeQuery(int tl, int tr, int l = -1, int r = -1, int v = 1) {
        if (v == 1 && l == -1 && r == -1) {
            l = 0;
            r = n - 1;
        }
        if (l > tr || r < tl) {
            return IDENTITY;
        }
        if (l >= tl && r <= tr) {
            return segtree[v];
        }
        int m = (l + r) / 2;
        return func(rangeQuery(tl, tr, l, m, 2 * v), rangeQuery(tl, tr, m + 1, r, 2 * v + 1));
    }
};

// segmentTreeBasicLazy
template <typename T>
struct segmentTreeBasicLazy {
    vector<T> segtree;
    vector<T> lazy;
    //Manipulate the lazy array

    int n;
    bool RANGER;
    T IDENTITY;

    T func(const T &a, const T &b) {
        return min(a, b);
        //ALWAYS CHECK MUL for segtree update
        // Check if the function is correct, for example for gcd it should be __gcd(a, b)
        // And non commutative functions, for example subtraction, should be handled separately
        // Overlapping subproblems should be handled(Segtrees are better in this case)
    }

    segmentTreeBasicLazy(const int size, const T iden = INF, const bool r = false) {
        IDENTITY = iden;
        n = size;
        RANGER = r;

        segtree.assign(4 * n, IDENTITY);
        lazy.resize(4 * n);
    }

    segmentTreeBasicLazy(const vector<T> &arr, const T iden = INF, const bool r = false) {

        IDENTITY = iden;
        n = arr.size();
        RANGER = r;

        segtree.resize(4 * n);
        lazy.resize(4 * n);
        for (int i = 0; i < n; i++) rangeUpdate(i, i, arr[i]);
    }

    void rangeUpdate(int l, int r, T delta_val, int v = 1, int tl = -1, int tr = -1) {
        if (v == 1 && tl == -1 && tr == -1) {
            tl = 0;
            tr = n - 1;
        }
        if (lazy[v] != 0) {
            segtree[v] += lazy[v] * (RANGER?(tr - tl + 1):1);
            if (tl != tr) {
                lazy[2 * v] += lazy[v];
                lazy[2 * v + 1] += lazy[v];
            }
            lazy[v] = 0;
        }
        if (tl >= l && tr <= r) {
            segtree[v] += delta_val * (RANGER?(tr - tl + 1):1);
            if (tl != tr) {
                lazy[2 * v] += delta_val;
                lazy[2 * v + 1] += delta_val;
            }
            return;
        }
        if (tr < l) return;
        if (tl > r) return;
        int m = (tl + tr) / 2;
        rangeUpdate(l, r, delta_val, 2 * v, tl, m);
        rangeUpdate(l, r, delta_val, 2 * v + 1, m + 1, tr);
        segtree[v] = func(segtree[2 * v], segtree[2 * v + 1]);
    }

    T rangeQuery(int tl, int tr, int l = -1, int r = -1, int v = 1) {
        if (v == 1 && l == -1 && r == -1) {
            l = 0;
            r = n - 1;
        }
        if (lazy[v] != 0) {
            segtree[v] += lazy[v] * (RANGER?(r - l + 1):1);
            if (l != r) {
                lazy[2 * v] += lazy[v];
                lazy[2 * v + 1] += lazy[v];
            }
            lazy[v] = 0;
        }
        if (l > tr || r < tl) {
            return IDENTITY;
        }
        if (l >= tl && r <= tr) {
            return segtree[v];
        }
        int m = (l + r) / 2;
        return func(rangeQuery(tl, tr, l, m, 2 * v), rangeQuery(tl, tr, m + 1, r, 2 * v + 1));
    }
};

// Cordinate Compressor -> O(nlogn)
map<ll, int> cordinateCompressor(vector<ll> &inputs, const bool distinctOnly = true) {
    sort(inputs.begin(), inputs.end());
    // if (distinctOnly) {
    //     inputs.erase(unique(inputs.begin(), inputs.end()), inputs.end());
    // }
    map<ll, int> compressed;
    int c = 0;
    for (int i = 0; i < inputs.size(); i++) {
        if (i == 0 || inputs[i] != inputs[i - 1] || !distinctOnly) compressed[inputs[i]] = c++;
    }

    return compressed;
}

// Node for Dynamic Segment Tree
struct node {
    ll val;
    node *left, *right;

    node (ll value = 0) {
        val = value;
        left = nullptr;
        right = nullptr;
    }
};

// Dynamic Segment Tree -> O(logn) per query
template <typename T>
struct segmentTreeDynamic {
    node *root;
    T IDENTITY;


    T func(const T &a, const T &b) {
        return min(a, b);
        // Check if the function is correct, for example for gcd it should be __gcd(a, b)
        // And non commutative functions, for example subtraction, should be handled separately
        // Overlapping subproblems should be handled(Segtrees are better in this case)
    }

    segmentTreeDynamic(const int iden = INF) {
        IDENTITY = iden;
        root = new node(IDENTITY);
    }

    // Usage pointUpdate(pos, new_val, 0, INF, root);, INF is must(generally)
    void pointUpdate(ll pos, T new_val, ll l, ll r, node *curr) {

        if (l == r) {
            curr->val = new_val;
            return;
        }

        ll m = (l + r) / 2;
        if (pos <= m) {
            if (!curr->left) curr->left = new node(IDENTITY);
            pointUpdate(pos, new_val, l, m, curr->left);
        } else {
            if (!curr->right) curr->right = new node(IDENTITY);
            pointUpdate(pos, new_val, m + 1, r, curr->right);
        }

        curr->val = func(curr->left?curr->left->val:IDENTITY, curr->right?curr->right->val:IDENTITY);
    }

    T rangeQuery(ll tl, ll tr, ll l, ll r, node *curr) {
        if (l > tr || r < tl) return IDENTITY;
        if (l >= tl && r <= tr) return curr->val;
        ll m = (l + r) / 2;
        T lefts = curr->left?rangeQuery(tl, tr, l, m, curr->left):IDENTITY;
        T rights = curr->right?rangeQuery(tl, tr, m + 1, r, curr->right):IDENTITY;
        return func(lefts, rights);
    }
};

//Tree implementation
template <typename T>
struct Tree {
    T n;
    vector<vector<T>> adj;
    vector<T> depth;
    vector<vector<T>> anc;
    T ancSize;

    Tree() {}

    Tree(const vector<vector<T>> &edges, const T &n, const T logs = 30) {
        this->n = n;
        adj = edges;
        depth.resize(n);
        anc = vector<vector<T>> (n, vector<T> (logs, -1));
        ancSize = logs;
        depthify(0, -1);
    }

    //precompute lca table and depth(rooted at 0)
    void depthify(T ver, T par, T level = 0) {
        depth[ver] = level;
        anc[ver][0] = par;
        for (int i = 1; i < ancSize; i++) {
            if (anc[ver][i - 1] == -1) break;
            anc[ver][i] = anc[anc[ver][i - 1]][i - 1];
        }

        for (auto &child : adj[ver]) {
            if (child == par) continue;
            depthify(child, ver, level + 1);
        }
    }

    //log n lca implemented
    ll lca(ll u, ll v) {
        if (depth[u] < depth[v]) swap(u, v);
        ll logs = ancSize;
        while (depth[u] > depth[v]) {
            logs--;
            if (anc[u][logs] == -1) continue;
            if (depth[anc[u][logs]] >= depth[v]) u = anc[u][logs];
        }
        if (u == v) return u;
        for (int l = ancSize - 1; l >= 0; l--) {
            if (anc[u][l] != anc[v][l]) {
                u = anc[u][l];
                v = anc[v][l];
            }
        }
        if (u == v) return u;
        return anc[u][0];
    }

    ll dist(ll u, ll v) {
        ll a = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[a];
    }
};

void judgeio() {
    #ifndef ONLINE_JUDGE
        freopen("input.in", "r", stdin);
        freopen("output.out", "w", stdout);
    #endif
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    //judgeio();
    int t;
    cin >> t; cin.ignore();

    for (int i = 0; i < t; i++) solveTest();
    //solveTest();

    return 0;
}

//solving a test case
void solveTest() {
    ll n;
    cin >> n; cin.ignore();

    //vector<ll> a(n);
    //readvec(a);

    cout << 0 << endl;
}