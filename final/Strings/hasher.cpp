// Rabin-Karp - String Matching + Hashing O(n+m)
class Hash {
public:
    vector<ll> state;
    vector<ll> bases;
    vector<ll> MOD;
    vector<ll> INV;
    vector<vector<ll>> preservePow;
    ll GLOB;
    ll PRESERVE;
    ll HASHES;

    Hash(ll PRE = 1000000) {
        HASHES = 2;
        PRESERVE = PRE;
        state.resize(HASHES + 1);
        bases.resize(HASHES);
        MOD.resize(HASHES);
        INV.resize(HASHES);
        bases = {2, 3};
        MOD = {1000000007, 1000000009};
        for (ll i = 0; i < HASHES; i++) INV[i] = modinv(bases[i], MOD[i]);
        GLOB = pow(10, 18);
        preservePow = vector<vector<ll>>(HASHES + 1, vector<ll>(PRESERVE + 1, 1));
        for (int i = 1; i < PRESERVE; i++) {
            for (int j = 0; j < HASHES; j++) preservePow[j][i] = (preservePow[j][i - 1] * bases[j]) % MOD[j];
        }
    }

    void addLeft(ll c) {
        for (int i = 0; i < HASHES; i++) {
            state[i] += modmul(preservePow[i][state[HASHES]], c - 'a', MOD[i]);
            state[i] %= MOD[i];
        }
        state[HASHES]++;
    }

    void addRight(ll c) {
        for (int i = 0; i < HASHES; i++) {
            state[i] *= bases[i];
            state[i] += c - 'a';
            state[i] %= MOD[i];
        }
        state[HASHES]++;
    }

    void removeLeft(ll c) {
        state[HASHES]--;
        for (int i = 0; i < HASHES; i++) {
            state[i] -= modmul(preservePow[i][state[HASHES]], c - 'a', MOD[i]);
            state[i] += MOD[i];
            state[i] %= MOD[i];
        }
    }

    void removeRight(ll c) {
        state[HASHES]--;
        for (int i = 0; i < HASHES; i++) {
            state[i] -= c - 'a';
            state[i] += MOD[i];
            state[i] %= MOD[i];
            state[i] *= modinv(bases[i], MOD[i]);
            state[i] %= MOD[i];
        }
    }

    ll global() {
        ll ret = 1;
        for (ll i = 0; i <= HASHES; i++) ret =  modmul(ret, state[i], GLOB);
        return ret;
    }

    void reset() {
        for (ll i = 0; i <= HASHES; i++) state[i] = 0;
    }
};
