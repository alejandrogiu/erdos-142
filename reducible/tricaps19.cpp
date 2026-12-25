// Is there a reducible subset of G = (Z/3)^(n-1) x Z/9 with 3 M - 1 points, M = the size of
// the maximal caps of AG(n,3)?  Such a set meets the cosets of H = {x : 3x = 0} in caps of
// sizes (M, M, M-1) in some order.  Exhaustive test for n = 3 (M = 9) and n = 4 (M = 20).
//
// Coordinates and midpoint rule as in tricaps.cpp (docs/v4-cota.md, Lema A): a set is a
// triple (A0, A1, A2) of caps of H and, for a_k in A_k,
//   a0 + a1 + a2 =  0  <=>  a1 is the midpoint of a0 and a2,
//   a0 + a1 + a2 = -u  <=>  a0 is the midpoint of a1 and a2,
//   a0 + a1 + a2 =  u  <=>  a2 is the midpoint of a0 and a1.
// Normalisation (docs/g4-cota.md): the first removed point is u in A2, hence A1 and -A0 are
// disjoint; one of the classes of size M among A0, A1 is the input cap K; u runs over
// representatives of the orbits of the linear parts of Stab(K) on H \ {0}.
//   case I   : A0 = K, |A1| = M,   |A2| = M-1
//   case II  : A0 = K, |A1| = M-1, |A2| = M
//   case III : A1 = K, |A0| = M-1, |A2| = M
// The lists of caps are complete: every cap is AGL-equivalent to one containing 0, e1, e2, and
// those are found by exhaustive search (caps of size M-1 need not lie in a maximal cap).
// usage: tricaps19 n capfile threads [control]
//   control (any 5th argument): stop at the first reducible triple and print it.
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <unordered_map>
#include <vector>
#ifdef _OPENMP
#include <omp.h>
#else
static void omp_set_num_threads(int) {}
#endif
using namespace std;
typedef unsigned __int128 mask;
typedef array<uint8_t, 81> perm_t;
static int n, N;
static int addt[81][81], negt[81];
static inline mask bit(int i) { return ((mask)1) << i; }
static inline int pc(mask x) { return __builtin_popcountll((uint64_t)x) + __builtin_popcountll((uint64_t)(x >> 64)); }
static inline int low(mask x) { uint64_t lo = (uint64_t)x; return lo ? __builtin_ctzll(lo) : 64 + __builtin_ctzll((uint64_t)(x >> 64)); }
struct H128 { size_t operator()(mask x) const { return (uint64_t)x * 0x9E3779B97F4A7C15ULL ^ (uint64_t)(x >> 64) * 0xC2B2AE3D27D4EB4FULL; } };
static void digits(int i, int *v) { for (int j = 0; j < n; j++) { v[j] = i % 3; i /= 3; } }
static int undig(const int *v) { int r = 0; for (int j = n - 1; j >= 0; j--) r = r * 3 + ((v[j] % 3 + 3) % 3); return r; }
static bool iscap(mask S) {
    for (mask X = S; X; X &= X - 1) { int x = low(X); for (mask Z = X & (X - 1); Z; Z &= Z - 1) { int z = low(Z); if (S & bit(negt[addt[x][z]])) return false; } }
    return true;
}
static vector<mask> dfs_found;
static void dfs(mask S, mask allowed, int size, int target) {
    if (size == target) { dfs_found.push_back(S); return; }
    if (size + pc(allowed) < target) return;
    while (allowed) {
        int y = low(allowed); allowed &= allowed - 1;
        if (size + 1 + pc(allowed) < target) return;
        mask na = allowed;
        for (mask X = S; X; X &= X - 1) { int x = low(X); na &= ~bit(negt[addt[x][y]]); na &= ~bit(addt[addt[x][x]][negt[y]]); na &= ~bit(addt[addt[y][y]][negt[x]]); }
        dfs(S | bit(y), na, size + 1, target);
    }
}
static mask applyp(const perm_t &p, mask S) { mask T = 0; for (; S; S &= S - 1) T |= bit(p[low(S)]); return T; }
// peel (S0, S1, S2) with the midpoint rule; true if everything can be removed
static inline bool peel(mask S0, mask S1, mask S2, const int *tau) {
    mask S[3] = {S0, S1, S2};
    bool changed = true;
    while (changed) {
        changed = false;
        for (int k = 0; k < 3; k++) {
            mask A = S[(k + 1) % 3], B = S[(k + 2) % 3];
            for (mask Y = S[k]; Y; Y &= Y - 1) { int y = low(Y); int t = addt[tau[k]][negt[y]]; bool mid = false;
                for (mask X = A; X; X &= X - 1) if (B & bit(addt[t][negt[low(X)]])) { mid = true; break; }
                if (!mid) { S[k] &= ~bit(y); changed = true; } }
        }
    }
    return !(S[0] | S[1] | S[2]);
}
int main(int argc, char **argv) {
    if (argc < 4 || (atoi(argv[1]) != 3 && atoi(argv[1]) != 4)) { fprintf(stderr, "usage: tricaps19 n capfile threads [control], n = 3 or 4\n"); return 2; }
    n = atoi(argv[1]); N = 1; for (int i = 0; i < n; i++) N *= 3;
    omp_set_num_threads(atoi(argv[3])); bool control = argc > 4;
    for (int a = 0; a < N; a++) { int v[4], w[4], r[4]; digits(a, v); for (int j = 0; j < n; j++) r[j] = -v[j]; negt[a] = undig(r);
        for (int b = 0; b < N; b++) { digits(b, w); for (int j = 0; j < n; j++) r[j] = v[j] + w[j]; addt[a][b] = undig(r); } }
    mask K = 0; { FILE *f = fopen(argv[2], "r"); if (!f) { fprintf(stderr, "cannot open %s\n", argv[2]); return 2; }
      int x; while (fscanf(f, "%d", &x) == 1) { if (x < 0 || x >= N) return 2; K |= bit(x); } fclose(f); }
    int s = pc(K);
    if (!iscap(K)) { printf("input is not a cap\n"); return 1; }
    // generators of AGL(n,3) as permutations
    vector<perm_t> gens;
    for (int i = 0; i < n; i++) { perm_t p{}; int e[4] = {0,0,0,0}; e[i] = 1; int ei = undig(e); for (int a = 0; a < N; a++) p[a] = addt[a][ei]; gens.push_back(p); }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) { perm_t p{}; for (int a = 0; a < N; a++) { int v[4]; digits(a, v); v[i] += v[j]; p[a] = undig(v); } gens.push_back(p); }
    { perm_t p{}; for (int a = 0; a < N; a++) { int v[4]; digits(a, v); v[0] *= 2; p[a] = undig(v); } gens.push_back(p); }
    // orbit of K with a transversal: tr[i](K) = caps[i]; Schreier generators of Stab(K)
    unordered_map<mask, int, H128> idx; vector<mask> caps{K}; vector<perm_t> tr(1); for (int a = 0; a < N; a++) tr[0][a] = a; idx[K] = 0;
    vector<int> uf(N); iota(uf.begin(), uf.end(), 0);
    auto find = [&](int x) { while (uf[x] != x) x = uf[x] = uf[uf[x]]; return x; };
    long long schreier = 0;
    for (size_t i = 0; i < caps.size(); i++) for (auto &g : gens) {
        perm_t gt; for (int a = 0; a < N; a++) gt[a] = g[tr[i][a]];
        mask T = applyp(g, caps[i]);
        auto it = idx.find(T);
        if (it == idx.end()) { idx[T] = caps.size(); caps.push_back(T); tr.push_back(gt); continue; }
        // st = tr[j]^-1 o g o tr[i] fixes K; its linear part is x -> st(x) - st(0)
        const perm_t &tj = tr[it->second]; perm_t inv; for (int a = 0; a < N; a++) inv[tj[a]] = a;
        perm_t st; for (int a = 0; a < N; a++) st[a] = inv[gt[a]];
        if (applyp(st, K) != K) { printf("Schreier generator does not fix K\n"); return 1; }
        schreier++;
        for (int x = 1; x < N; x++) { int y = addt[st[x]][negt[st[0]]]; uf[find(x)] = find(y); }
    }
    printf("%d-caps in the AGL(%d,3)-orbit of the input: %zu\n", s, n, caps.size());
    vector<int> ureps; { vector<int> sz(N, 0); for (int x = 1; x < N; x++) sz[find(x)]++;
      vector<int> minrep(N, -1); for (int x = N - 1; x >= 1; x--) minrep[find(x)] = x;
      for (int x = 1; x < N; x++) if (minrep[find(x)] == x) ureps.push_back(x);
      printf("orbits of the linear parts of Stab(K) on the %d nonzero vectors (%lld Schreier generators): %zu, sizes", N - 1, schreier, ureps.size());
      for (int x : ureps) printf(" %d", sz[find(x)]); printf("; representatives"); for (int x : ureps) printf(" %d", x); printf("\n"); }
    // caps of size s-1 inside the maximal caps
    vector<mask> sub; sub.reserve(caps.size() * s);
    for (mask T : caps) for (mask X = T; X; X &= X - 1) sub.push_back(T & ~bit(low(X)));
    sort(sub.begin(), sub.end()); sub.erase(unique(sub.begin(), sub.end()), sub.end());
    // completeness of both lists: exhaustive search of the caps containing 0, e1, e2
    for (int target = s; target >= s - 1; target--) {
        int e1 = 1, e2 = 3; mask S = bit(0) | bit(e1) | bit(e2); mask allowed = 0; for (int a = 0; a < N; a++) allowed |= bit(a); allowed &= ~S;
        int pts[3] = {0, e1, e2}; for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++) if (a != b) { allowed &= ~bit(negt[addt[pts[a]][pts[b]]]); allowed &= ~bit(addt[addt[pts[a]][pts[a]]][negt[pts[b]]]); }
        dfs_found.clear(); dfs(S, allowed, 3, target);
        long long inlist = 0, expect = 0;
        if (target == s) { for (mask T : dfs_found) inlist += idx.count(T); for (mask T : caps) expect += ((T & S) == S); }
        else {
            // (s-1)-caps that are in no maximal cap: add their AGL-orbits to the list
            unordered_map<mask, int, H128> extra; vector<mask> q;
            for (mask T : dfs_found) if (!binary_search(sub.begin(), sub.end(), T) && extra.emplace(T, 0).second) q.push_back(T);
            for (size_t i = 0; i < q.size(); i++) for (auto &g : gens) { mask T = applyp(g, q[i]); if (extra.emplace(T, 0).second) q.push_back(T); }
            printf("%d-caps inside a %d-cap: %zu; in no %d-cap: %zu\n", s - 1, s, sub.size(), s, q.size());
            sub.insert(sub.end(), q.begin(), q.end()); sort(sub.begin(), sub.end());
            for (mask T : dfs_found) inlist += binary_search(sub.begin(), sub.end(), T); for (mask T : sub) expect += ((T & S) == S); }
        printf("%d-caps containing 0, e1, e2: exhaustive search %zu, of which in the list %lld; list members containing them %lld\n", target, dfs_found.size(), inlist, expect);
        if ((long long)dfs_found.size() != inlist || inlist != expect) { printf("MISMATCH\n"); return 1; }
        fflush(stdout);
    }
    mask negK = 0; for (mask X = K; X; X &= X - 1) negK |= bit(negt[low(X)]);
    vector<mask> Dbig, Dsub; for (mask T : caps) if (!(T & negK)) Dbig.push_back(T); for (mask T : sub) if (!(T & negK)) Dsub.push_back(T);
    sort(Dbig.begin(), Dbig.end());
    printf("%d-caps: %zu, disjoint from -K: %zu; %d-caps: %zu, disjoint from -K: %zu\n", s, caps.size(), Dbig.size(), s - 1, sub.size(), Dsub.size()); fflush(stdout);
    long long total[3] = {0, 0, 0}, good[3] = {0, 0, 0}; atomic<bool> stop(false);
    for (int u : ureps) {
        vector<mask> Pbig, Psub; for (mask T : caps) if (T & bit(u)) Pbig.push_back(T); for (mask T : sub) if (T & bit(u)) Psub.push_back(T);
        sort(Pbig.begin(), Pbig.end());
        int tau[3] = {negt[u], 0, u};
        for (int c = 0; c < 3; c++) {
            const vector<mask> &D = c == 0 ? Dbig : Dsub, &P = c == 0 ? Psub : Pbig;
            const vector<mask> &O = D.size() >= P.size() ? D : P, &I = D.size() >= P.size() ? P : D; bool Douter = D.size() >= P.size();
            long long tt = 0, gg = 0;
            #pragma omp parallel for schedule(dynamic, 64) reduction(+:tt, gg)
            for (size_t i = 0; i < O.size(); i++) {
                for (size_t j = 0; j < I.size(); j++) {
                    if (control && stop) break;
                    mask d = Douter ? O[i] : I[j], p = Douter ? I[j] : O[i];
                    mask S0 = c == 2 ? d : K, S1 = c == 2 ? K : d;
                    tt++;
                    if (peel(S0, S1, p, tau)) { gg++;
                        if (control) {
                            #pragma omp critical
                            { if (!stop) { printf("example u=%d:", u); mask W[3] = {S0, S1, p}; for (int k = 0; k < 3; k++) { printf(" |"); for (mask X = W[k]; X; X &= X - 1) printf(" %d", low(X)); } printf("\n"); stop = true; } }
                        } }
                }
            }
            total[c] += tt; good[c] += gg;
            printf("u = %d, case %s: triples %lld, reducible %lld\n", u, c == 0 ? "I" : c == 1 ? "II" : "III", tt, gg); fflush(stdout);
            if (control && stop) break;
        }
        if (control && stop) break;
    }
    printf("triples tested: %lld + %lld + %lld = %lld, reducible: %lld\n", total[0], total[1], total[2], total[0] + total[1] + total[2], good[0] + good[1] + good[2]);
    return 0;
}
