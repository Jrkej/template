struct fenwicktree{
    int n;
    vll bit;
    fenwicktree(){}
    fenwicktree(vll &a){
        n=a.size()+1;
        bit.assign(n+1,0);
        for(int i=0;i<n-1;i++){
            add(i,a[i]);
        }
    }
    void add(ll ind,ll val){
        for(int j=++ind;j<n;j+=j&-j){
            bit[j]+=val;
        }
    }
    ll sum(ll r){
        ll ans=0;
        for(int j=++r;j>0;j-=j&-j){
            ans+=bit[j];
        }
        return ans;
        }
};
struct fenwicktreeRange{
    vll b;
    fenwicktree b1,b2;
    int n;
    fenwicktreeRange(vll &a){
        n=a.size()+1;
        b.assign(n,0);
        b1=fenwicktree(b);
        b2=fenwicktree(b);
        for(int i=0;i<n-1;i++){
            add(i,i,a[i]);
        }
    }
    void add(ll l,ll r,ll val){
        b1.add(l,val);
        b1.add(r+1,-val);
        b2.add(l,val*(l-1));
        b2.add(r+1,-val*r);
    }
    ll sum(ll r){
        return b1.sum(r)*r-b2.sum(r);
    }
};