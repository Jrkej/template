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