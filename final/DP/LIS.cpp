//LIS in nlogn(pushes LIS in a vector,
for LNDS, put >= in s=m+1 line):
vll LIS(vll &v){
    ll n=v.size()-1;
    vll parent(n+1);
    vector<pair<ll,ll>>
    best(n+1,{INF,-1});
    best[0]={-INF,-2};
    vll lis;
    in(1,n){
        ll s=0;
        ll e=n;
        while(e>s){
            ll m=(s+e)/2;
            if(v[i]>best[m].first) s=m+1;
            else e=m;
        }
        best[s]={v[i],i};
        parent[i]=best[s-1].second;
    }
    ll li;
    inr(n,1){
        if(best[i].first!=INF){
            li=best[i].second;
            break;
        }
    }
    while(li>0){
        lis.pb(v[li]);
        li=parent[li];
    }
    ll sz=lis.size();
    in(0,sz/2-1)
    swap(lis[i],lis[sz-i-1]);
    return lis;
}