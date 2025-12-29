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