// Is there a reducible subset of (Z/9)^2 with at least K points (K >= 28)?
//
// H = 3 (Z/9)^2 has 9 cosets, each a copy of AG(2,3).  A reducible set meets every coset in a
// cap, so in at most 4 points, and the total deficit sum(4 - |S n coset|) is at most 36 - K.
// Three cosets whose classes are collinear in (Z/9)^2 / H form a coset of a subgroup Z/3 x Z/9;
// for each of the 12 such lines the program tabulates the triples of choices whose union is
// reducible.  A depth-first search then assigns the 9 cosets subject to these tables, checks
// that the partial unions are reducible (subsets of reducible sets are reducible), and tests
// every complete assignment from the definition.
//
// Symmetry (docs/m9-cota.md): the first coset carries a fixed 4-cap, and the choices for the
// second coset are taken up to the stabiliser of that cap and of the second coset.
//
// usage: cosets9 K [nosym]     nosym: keep all choices for the second coset (cross-check)
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <atomic>
#ifdef _OPENMP
#include <omp.h>
#endif
using namespace std;
typedef unsigned __int128 mask;
static inline mask bit(int i) { return ((mask)1) << i; }
static inline int low(mask x) { unsigned long long lo = (unsigned long long)x; return lo ? __builtin_ctzll(lo) : 64 + __builtin_ctzll((unsigned long long)(x >> 64)); }
static int refl[81][81]; // refl[y][x] = 2y - x
static bool reducible(mask S) {
    bool changed = true;
    while (S && changed) {
        changed = false;
        for (mask Y = S; Y; Y &= Y - 1) {
            int y = low(Y); bool mid = false;
            for (mask X = S & ~bit(y); X; X &= X - 1) { int x = low(X); int z = refl[y][x]; if (z != x && (S & bit(z))) { mid = true; break; } }
            if (!mid) { S &= ~bit(y); changed = true; }
        }
    }
    return !S;
}
static int K, NO; static vector<mask> opts[9]; static vector<int> osz[9];
static mask witness; static std::atomic<bool> found(false);
// quotient lines: triples of positions (in the coset order) and, for each, the table of compatible option triples
static int order[9][2] = {{0,0},{1,0},{2,0},{0,1},{0,2},{1,1},{2,2},{2,1},{1,2}};
struct Line { int a, b, c; vector<vector<unsigned long long>> ok; }; // ok[i*NO+j] = bitset over k (3 words)
static vector<Line> lines; static vector<int> closes[9]; // lines completed when position p is assigned
static int choice[9];
#pragma omp threadprivate(choice)
static void dfs(int lvl, mask S, int deficit, long long *cnt) {
    if (found) return;
    if (lvl == 9) {
        if (!reducible(S)) return;
        cnt[9]++;
        #pragma omp critical
        { if (!found) { found = true; witness = S; } }
        return; }
    unsigned long long allow[3] = {~0ULL, ~0ULL, ~0ULL};
    for (int li : closes[lvl]) { const Line &L = lines[li]; const auto &row = L.ok[choice[L.a] * NO + choice[L.b]]; for (int w = 0; w < 3; w++) allow[w] &= row[w]; }
    for (int i = 0; i < NO; i++) {
        if (!(allow[i >> 6] >> (i & 63) & 1)) continue;
        int dd = deficit + 4 - osz[lvl][i]; if (dd > 36 - K) break; // options sorted by decreasing size
        mask T = S | opts[lvl][i];
        if (lvl >= 4 && lvl < 8 && !reducible(T)) continue;
        cnt[lvl]++; choice[lvl] = i;
        dfs(lvl + 1, T, dd, cnt);
    }
}
int main(int argc, char **argv) {
    if (argc < 2 || atoi(argv[1]) < 28 || atoi(argv[1]) > 36) { fprintf(stderr, "usage: cosets9 K [nosym], 28 <= K <= 36\n"); return 2; }
    K = atoi(argv[1]); bool nosym = argc > 2;
    for (int y = 0; y < 81; y++) for (int x = 0; x < 81; x++) { int a = (2 * (y % 9) - x % 9 + 18) % 9, b = (2 * (y / 9) - x / 9 + 18) % 9; refl[y][x] = a + 9 * b; }
    for (int q = 0; q < 9; q++) {
        int pts[9], n = 0;
        for (int p = 0; p < 81; p++) if (p % 9 % 3 == order[q][0] && p / 9 % 3 == order[q][1]) pts[n++] = p;
        vector<pair<int, int>> v;
        for (int m = 0; m < 512; m++) { mask S = 0; int c = 0; for (int i = 0; i < 9; i++) if (m >> i & 1) { S |= bit(pts[i]); c++; }
            if (c <= 4 && c >= 4 - (36 - K) && reducible(S)) v.push_back({-c, m}); }
        sort(v.begin(), v.end());
        for (auto &pr : v) { mask S = 0; for (int i = 0; i < 9; i++) if (pr.second >> i & 1) S |= bit(pts[i]); opts[q].push_back(S); osz[q].push_back(-pr.first); }
    }
    NO = opts[0].size();
    printf("K = %d, options per coset: %d\n", K, NO);
    for (int a = 0; a < 9; a++) for (int b = a + 1; b < 9; b++) for (int c = b + 1; c < 9; c++)
        if ((order[a][0] + order[b][0] + order[c][0]) % 3 == 0 && (order[a][1] + order[b][1] + order[c][1]) % 3 == 0) {
            Line L; L.a = a; L.b = b; L.c = c; L.ok.assign((size_t)NO * NO, vector<unsigned long long>(3, 0));
            long long good = 0;
            #pragma omp parallel for schedule(dynamic, 1) reduction(+:good)
            for (int i = 0; i < NO; i++) for (int j = 0; j < NO; j++) {
                if (8 - osz[a][i] - osz[b][j] > 36 - K) continue;
                for (int k = 0; k < NO; k++) { if (12 - osz[a][i] - osz[b][j] - osz[c][k] > 36 - K) break;
                    if (reducible(opts[a][i] | opts[b][j] | opts[c][k])) { L.ok[i * NO + j][k >> 6] |= 1ULL << (k & 63); good++; } }
            }
            closes[c].push_back(lines.size()); lines.push_back(L);
            if (lines.size() == 1) printf("compatible triples on the first line: %lld\n", good);
        }
    printf("lines: %zu\n", lines.size()); fflush(stdout);
    // Symmetry.  Some coset has 4 points (K >= 28); translate it to H = coset 0.  The stabiliser of H in
    // Aff((Z/9)^2) acts on H as AGL(2,3), which is transitive on 4-caps: coset 0 = opts[0][0].
    // Among the choices for coset 1 keep one per orbit of the stabiliser of (opts[0][0], coset 1).
    vector<char> keep1(NO, 1); long long nstab = 0;
    {
        mask c0 = opts[0][0]; mask coset1 = 0; for (int p = 0; p < 81; p++) if (p % 9 % 3 == order[1][0] && p / 9 % 3 == order[1][1]) coset1 |= bit(p);
        for (int a = 0; a < 9; a++) for (int b = 0; b < 9; b++) for (int c = 0; c < 9; c++) for (int d = 0; d < 9; d++) {
            if ((a * d - b * c) % 3 == 0) continue;
            for (int t = 0; t < 81; t++) {
                int perm[81]; for (int p = 0; p < 81; p++) { int x = p % 9, y = p / 9; perm[p] = (a * x + b * y + t % 9) % 9 + 9 * ((c * x + d * y + t / 9) % 9); }
                auto img = [&](mask S) { mask T = 0; for (; S; S &= S - 1) T |= bit(perm[low(S)]); return T; };
                if (img(c0) != c0 || img(coset1) != coset1) continue;
                nstab++;
                if (!nosym) for (int j = 0; j < NO; j++) { mask T = img(opts[1][j]); int k = 0; while (opts[1][k] != T) k++; if (k < j) keep1[j] = 0; }
            }
        }
    }
    { int kept = 0; for (int j = 0; j < NO; j++) kept += keep1[j]; printf("stabiliser of (coset 0 choice, coset 1): %lld; coset 1 choices kept: %d of %d\n", nstab, kept, NO); fflush(stdout); }
    long long tot[10] = {0};
    #pragma omp parallel
    {
        long long cnt[10] = {0};
        #pragma omp for schedule(dynamic, 1) collapse(2)
        for (int i = 0; i < 1; i++) for (int j = 0; j < NO; j++) {
            int dd = 8 - osz[0][i] - osz[1][j]; if (dd > 36 - K || !keep1[j]) continue;
            cnt[1]++; choice[0] = i; choice[1] = j; dfs(2, opts[0][i] | opts[1][j], dd, cnt);
        }
        #pragma omp critical
        for (int l = 0; l < 10; l++) tot[l] += cnt[l];
    }
    for (int l = 1; l <= 8; l++) printf("partial assignments with %d cosets: %lld\n", l + 1, tot[l]);
    printf("complete assignments that are reducible: %lld\n", tot[9]);
    if (found) { printf("FOUND:"); for (mask X = witness; X; X &= X - 1) printf(" %d,%d", low(X) % 9, low(X) / 9); printf("\n"); }
    else printf("NONE: no reducible subset of (Z/9)^2 has >= %d points\n", K);
}
