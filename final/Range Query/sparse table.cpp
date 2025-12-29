struct sparseTable{
    vll lg; vvll sp;
    ll merge(ll a,ll b){
        return a+b;
    }
    ll query(ll l,ll r){
        ll n = r-l+1;
        ll k = lg[n];
        ll val = 0;
        for (ll i=k;i>=0;i--){
            if (l+(1<<i)-1 <= r){
                val = merge(val,sp[l][i]);
                l += 1<<i;
            }
        }
        return val;
        // return
        merge(sp[l][k],sp[r+1-(1<<k)][k]);
        // resolve query in O(1)
    }
    void init(vll& a){
        ll n = a.size();
        lg.assign(n+5,-1);
        for (ll i=1;i<=n;i++)
            lg[i] = lg[i/2]+1;
        ll m = lg[n]+1;
        sp.assign(n,vll(m+1,mod));
        for (ll i=0;i<n;i++)
            sp[i][0] = a[i];
        for (ll i=1;i<=m;i++){
            for (ll j=0;j-1+(1<<i)<n;j++){
                sp[j][i] =
                merge(sp[j][i-1],sp[j+(1<<(i-1))][i-1]);
            }
        }
    }
};