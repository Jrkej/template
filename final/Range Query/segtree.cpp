template <typename T>
struct segmentTreeBasic {
    vector<T> segtree;
    int n;
    T IDENTITY;

    T func(const T &a, const T &b) {
        return min(a, b);
    }

    segmentTreeBasic(const int size, const T iden = INF) {
        IDENTITY = iden;
        n = size;
        segtree.assign(4 * n, IDENTITY);
    }

    segmentTreeBasic(const vector<T> &arr, const T iden = INF) {

        IDENTITY = iden;
        n = arr.size();

        segtree.resize(4 * n);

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
            return segtree[v];
        }
        int m = (l + r) / 2;
        if (pos <= m) {
            return pointQuery(pos, l, m, 2 * v);
        } else {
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