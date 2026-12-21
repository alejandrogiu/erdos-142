// Can three maximal caps, one in each coset of H = {x : 3x = 0}, form a reducible subset of
// G = (Z/3)^(n-1) x Z/9?  Exhaustive test for n = 3 (9-caps) and n = 4 (20-caps).
//
// H-coordinates: with g = (0,...,0,1) and u = 3g in H, the coset C_k = H + k g is identified
// with H by h + k g <-> h.  For a_k in C_k (k = 0, 1, 2), in H-coordinates:
//   a0 + a1 + a2 =  0  <=>  a1 is the midpoint of a0 and a2,
//   a0 + a1 + a2 = -u  <=>  a0 is the midpoint of a1 and a2,
//   a0 + a1 + a2 =  u  <=>  a2 is the midpoint of a0 and a1.
// Normalisation (docs/v4-cota.md): A0 = the input cap, the first removed point is u in A2,
// hence A1 is disjoint from -A0.  The program runs over all u != 0, all such A1 and all A2
// containing u, and peels each triple from the definition.
//
// It first checks that every maximal cap is in the AGL(n,3)-orbit of the input cap.
// usage: tricaps n capfile threads [s2]
//   capfile: the points of one maximal cap of AG(n,3), as integers v0 + 3 v1 + 9 v2 + ...
//   s2 = (cap size) - 1: control run, A2 ranges over the caps of that size inside maximal
//        caps; stops at the first reducible triple and prints it.
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <unordered_set>
#ifdef _OPENMP
#include <omp.h>
#else
static void omp_set_num_threads(int) {}   // built without OpenMP: single thread
#endif
using namespace std;
typedef unsigned __int128 mask;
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
static long long dfs_count; static vector<mask> dfs_found;
static void dfs(mask S, mask allowed, int size, int target) {
    if (size == target) { dfs_count++; dfs_found.push_back(S); return; }
    if (size + pc(allowed) < target) return;
    while (allowed) {
        int y = low(allowed); allowed &= allowed - 1;
        if (size + 1 + pc(allowed) < target) return;
        mask na = allowed;
        for (mask X = S; X; X &= X - 1) { int x = low(X); na &= ~bit(negt[addt[x][y]]); na &= ~bit(addt[addt[x][x]][negt[y]] ); na &= ~bit(addt[addt[y][y]][negt[x]]); }
        dfs(S | bit(y), na, size + 1, target);
    }
}
int main(int argc, char **argv) {
    if (argc < 4 || (atoi(argv[1]) != 3 && atoi(argv[1]) != 4)) { fprintf(stderr, "usage: tricaps n capfile threads [s2], n = 3 or 4\n"); return 2; }
    n = atoi(argv[1]); N = 1; for (int i = 0; i < n; i++) N *= 3;
    omp_set_num_threads(atoi(argv[3]));
    for (int a = 0; a < N; a++) { int v[4], w[4], r[4]; digits(a, v); for (int j = 0; j < n; j++) r[j] = -v[j]; negt[a] = undig(r);
        for (int b = 0; b < N; b++) { digits(b, w); for (int j = 0; j < n; j++) r[j] = v[j] + w[j]; addt[a][b] = undig(r); } }
    mask cap0 = 0; { FILE *f = fopen(argv[2], "r"); if (!f) { fprintf(stderr, "cannot open %s\n", argv[2]); return 2; }
      int x; while (fscanf(f, "%d", &x) == 1) { if (x < 0 || x >= N) { fprintf(stderr, "%s: point %d out of range 0..%d\n", argv[2], x, N - 1); fclose(f); return 2; } cap0 |= bit(x); }
      fclose(f); }
    int s = pc(cap0); int s2 = argc > 4 ? atoi(argv[4]) : s;
    if (!iscap(cap0)) { printf("input is not a cap\n"); return 1; }
    // generators of AGL(n,3) as permutations
    vector<vector<int>> gens;
    for (int i = 0; i < n; i++) { vector<int> p(N); int e[4] = {0,0,0,0}; e[i] = 1; int ei = undig(e); for (int a = 0; a < N; a++) p[a] = addt[a][ei]; gens.push_back(p); }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) { vector<int> p(N); for (int a = 0; a < N; a++) { int v[4]; digits(a, v); v[i] += v[j]; p[a] = undig(v); } gens.push_back(p); }
    { vector<int> p(N); for (int a = 0; a < N; a++) { int v[4]; digits(a, v); v[0] *= 2; p[a] = undig(v); } gens.push_back(p); }
    auto perm = [&](const vector<int> &p, mask S) { mask T = 0; for (; S; S &= S - 1) T |= bit(p[low(S)]); return T; };
    unordered_set<mask, H128> seen; vector<mask> caps{cap0}; seen.insert(cap0);
    for (size_t i = 0; i < caps.size(); i++) for (auto &g : gens) { mask T = perm(g, caps[i]); if (seen.insert(T).second) caps.push_back(T); }
    printf("%d-caps in the AGL(%d,3)-orbit of the input: %zu\n", s, n, caps.size());
    // completeness: every s-cap containing 0, e1, e2 is in the orbit (AGL is transitive on affinely independent triples)
    { int e1 = 1, e2 = 3; mask S = bit(0) | bit(e1) | bit(e2); mask allowed = 0; for (int a = 0; a < N; a++) allowed |= bit(a); allowed &= ~S;
      int pts[3] = {0, e1, e2}; for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++) if (a != b) { allowed &= ~bit(negt[addt[pts[a]][pts[b]]]); allowed &= ~bit(addt[addt[pts[a]][pts[a]]][negt[pts[b]]]); }
      dfs(S, allowed, 3, s);
      long long inorbit = 0, expect = 0; for (mask T : dfs_found) inorbit += seen.count(T); for (mask T : caps) expect += ((T & S) == S);
      printf("%d-caps containing 0, e1, e2: exhaustive search %lld, of which in the orbit %lld; orbit members containing them %lld\n", s, dfs_count, inorbit, expect);
      if (dfs_count != inorbit || dfs_count != expect) { printf("MISMATCH\n"); return 1; } }
    fflush(stdout);
    // caps for A2: the s-caps, or (control) all s2-subsets of them
    vector<mask> caps2;
    if (s2 == s) caps2 = caps; else { unordered_set<mask, H128> t; for (mask T : caps) for (mask X = T; X; X &= X - 1) t.insert(T & ~bit(low(X))); caps2.assign(t.begin(), t.end()); if (s2 != s - 1) return 1; }
    mask neg0 = 0; for (mask X = cap0; X; X &= X - 1) neg0 |= bit(negt[low(X)]);
    vector<mask> D; for (mask T : caps) if (!(T & neg0)) D.push_back(T);
    printf("caps disjoint from -A0: %zu; caps for A2: %zu\n", D.size(), caps2.size()); fflush(stdout);
    long long total = 0, good = 0; mask w0 = 0, w1 = 0, w2 = 0; int wu = -1; std::atomic<bool> stop(false);
    for (int u = 1; u < N; u++) {
        vector<mask> P; for (mask T : caps2) if (T & bit(u)) P.push_back(T);
        int tau[3] = {negt[u], 0, u};
        #pragma omp parallel for schedule(dynamic, 1) reduction(+:total, good)
        for (size_t i = 0; i < D.size(); i++) {
            for (size_t j = 0; j < P.size(); j++) {
                if (s2 != s && stop) break;
                total++;
                mask S[3] = {cap0, D[i], P[j]};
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
                if (!(S[0] | S[1] | S[2])) { good++;
                    #pragma omp critical
                    { if (wu < 0) { w0 = cap0; w1 = D[i]; w2 = P[j]; wu = u; } }
                    stop = true; }
            }
        }
        if (good && s2 != s) break;
        fprintf(stderr, "u = %d done: triples so far %lld, reducible %lld\n", u, total, good);
    }
    printf("triples tested: %lld, reducible: %lld\n", total, good);
    if (good) {
        // tricaps_cert.py turns this line into a certificate for verify.py
        printf("example u=%d:", wu); mask W[3] = {w0, w1, w2}; for (int k = 0; k < 3; k++) { printf(" |"); for (mask X = W[k]; X; X &= X - 1) printf(" %d", low(X)); } printf("\n"); }
    return 0;
}
