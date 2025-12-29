// jrke's special
// Codeforces - 2025 ICPC Asia Manila Regional/E_Long_Distance_Examination.cpp
// Codeforces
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
#define readvec(v) for (auto &e : (v)) cin >> e

const long long LIMIT = 1e9;
const long long MOD = 1e9+7;
const long long INF = 1e18;
const long long NINF = -1e17;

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

// C++ program to create comparator using function pointer
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

// Custom comparison function
bool customComparison(int a, int b) {
    return a < b; // it sorts in ascending order
} // sort(myVec.begin(), myVec.end(), customComparison);
