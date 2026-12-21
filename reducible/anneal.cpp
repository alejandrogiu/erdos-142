// Simulated annealing over addition orders for reducible subsets of Z/m1 x ... x Z/md.
// A permutation of the group is decoded greedily: a point is added iff it is not the midpoint
// of two distinct points added before.  usage: anneal m1,m2,.. iters seed [T0]
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <random>
#include <algorithm>
using namespace std;
int d, N; vector<int> mods;
vector<int> addt; vector<vector<int>> halves; // halves[s] = {y : 2y = s}
vector<int> cnt; vector<int> S; vector<char> in;
int decode(const vector<int>& perm, vector<int>* out) {
    fill(cnt.begin(), cnt.end(), 0); S.clear();
    for (int p : perm) {
        if (cnt[p]) continue;
        for (int x : S) for (int y : halves[addt[p * N + x]]) cnt[y]++;
        S.push_back(p);
    }
    if (out) *out = S;
    return S.size();
}
int main(int argc, char** argv) {
    if (argc < 4) { fprintf(stderr, "usage: anneal m1,m2,.. iters seed [T0]\n"); return 2; }
    for (char* t = strtok(argv[1], ","); t; t = strtok(nullptr, ",")) mods.push_back(atoi(t));
    d = mods.size(); N = 1; for (int m : mods) N *= m;
    long long iters = atoll(argv[2]); mt19937_64 rng(atoi(argv[3])); double T0 = argc > 4 ? atof(argv[4]) : 0.5;
    auto dig = [&](int i) { vector<int> v(d); for (int j = 0; j < d; j++) { v[j] = i % mods[j]; i /= mods[j]; } return v; };
    auto und = [&](const vector<int>& v) { int r = 0; for (int j = d - 1; j >= 0; j--) r = r * mods[j] + v[j]; return r; };
    addt.resize((size_t)N * N); halves.resize(N); cnt.resize(N);
    for (int a = 0; a < N; a++) { auto v = dig(a); for (int b = 0; b < N; b++) { auto w = dig(b); for (int j = 0; j < d; j++) w[j] = (w[j] + v[j]) % mods[j]; addt[a * N + b] = und(w); } }
    for (int y = 0; y < N; y++) halves[addt[y * N + y]].push_back(y);
    vector<int> perm(N); for (int i = 0; i < N; i++) perm[i] = i; shuffle(perm.begin(), perm.end(), rng);
    vector<int> cur; int cs = decode(perm, &cur); int best = cs; vector<int> bestS = cur;
    uniform_real_distribution<double> U(0, 1);
    for (long long it = 0; it < iters; it++) {
        double T = T0 * (1.0 - (double)it / iters) + 0.02;
        vector<int> np = perm;
        int i = rng() % N, j = rng() % (cs + 3 < N ? cs + 3 : N);
        // move element at position i to position j (bias: insert near the front region where chosen points live)
        int v = np[i]; np.erase(np.begin() + i); np.insert(np.begin() + min(j, N - 1), v);
        vector<int> ns; int s = decode(np, &ns);
        if (s >= cs || U(rng) < exp((s - cs) / T)) {
            // canonical form: chosen points first (same decode result), keeps the permutation compact
            vector<char> mark(N, 0); for (int x : ns) mark[x] = 1;
            vector<int> rest; for (int x : np) if (!mark[x]) rest.push_back(x);
            perm = ns; perm.insert(perm.end(), rest.begin(), rest.end()); cs = s;
            if (s > best) { best = s; bestS = ns; fprintf(stderr, "it %lld best %d\n", it, best); }
        }
    }
    // output: size, then the points in addition order (reverse it for a removal order)
    printf("%d\n", best);
    for (int x : bestS) { auto v = dig(x); for (int j = 0; j < d; j++) printf("%d%c", v[j], j + 1 < d ? ',' : ' '); }
    printf("\n");
}
