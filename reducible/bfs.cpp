// Exact search for reducible subsets of (Z/m)^d with >= K points, by breadth-first
// enumeration of sets in "addition order".
//
// S is reducible iff its points can be added one at a time so that each new point y is
// not a mid-point of two distinct points added earlier (reverse of the removal order of
// Elsholtz-Roth, arXiv:2611.40206, Def. 2.1).  Mid(S) = {y : x+z=2y, x!=z in S} depends
// only on the set S, so level j+1 = { S + y : S in level j, y not in S, y not in Mid(S) }.
//
// Pruning (sound): a set T >= S reached from S has T\S inside A(S) = complement of
// (S u Mid(S)), and T has at most cap(c) points on every coset L of a cyclic subgroup of
// order c (reflection bound in dimension 1).  So, for each cyclic subgroup,
//   |T| <= |S| + sum over its cosets L of min(|A n L|, cap(c) - |S n L|).
// A branch is dropped when this is < K.
//
// Symmetry (sound for m prime, d = 2): the first two added points can be mapped to
// (0,0),(1,0) by an affine map, and the third to (0,1) or to (c,0); the reflection
// x -> 1-x identifies c with 1-c.  The start sets are given on the command line.
//
// usage: bfs m1,m2,...,md K  p1 p2 p3 ...   (group Z/m1 x ... x Z/md; start set as point
//        indices in mixed radix, first coordinate most significant)
// output: per level the number of sets kept; "FOUND" with an addition order, or
//         "NONE: no reducible set with >= K points extends the start set".
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <vector>
using namespace std;
typedef unsigned __int128 mask;
static int d, n, K;
static vector<int> mod;
static vector<vector<mask>> midm;         // midm[a][b] = mask of midpoints of a,b
static vector<vector<mask>> dirs;         // dirs[t] = lines of one parallel class
static vector<int> caps;            // cap for the lines of dirs[t]
static inline int pc(mask x) { return __builtin_popcountll((uint64_t)x) + __builtin_popcountll((uint64_t)(x >> 64)); }
static inline mask bit(int i) { return ((mask)1) << i; }

static mask midset(mask S) {
    int idx[128], c = 0;
    for (int i = 0; i < n; i++) if (S & bit(i)) idx[c++] = i;
    mask M = 0;
    for (int a = 0; a < c; a++) for (int b = a + 1; b < c; b++) M |= midm[idx[a]][idx[b]];
    return M;
}
static int ub(mask S, mask A) {
    int best = pc(A);
    for (auto &cls : dirs) {
        int s = 0;
        int cap = caps[&cls - &dirs[0]];
        for (mask L : cls) { int r = cap - pc(S & L); if (r < 0) r = 0; int a = pc(A & L); s += min(a, r); }
        best = min(best, s);
    }
    return best;
}
int main(int argc, char **argv) {
    { char *t = strtok(argv[1], ","); while (t) { mod.push_back(atoi(t)); t = strtok(NULL, ","); } }
    d = mod.size(); K = atoi(argv[2]);
    n = 1; for (int i = 0; i < d; i++) n *= mod[i];
    if (n > 127) { fprintf(stderr, "n too large\n"); return 2; }
    auto coord = [&](int i) { vector<int> c(d); for (int j = d - 1; j >= 0; j--) { c[j] = i % mod[j]; i /= mod[j]; } return c; };
    auto index = [&](const vector<int> &c) { int i = 0; for (int j = 0; j < d; j++) i = i * mod[j] + ((c[j] % mod[j]) + mod[j]) % mod[j]; return i; };
    midm.assign(n, vector<mask>(n, 0));
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (a != b) {
        auto x = coord(a), z = coord(b);
        for (int y = 0; y < n; y++) { auto c = coord(y); bool ok = true; for (int j = 0; j < d; j++) if ((x[j] + z[j] - 2 * c[j]) % mod[j] != 0) ok = false; if (ok) midm[a][b] |= bit(y); }
    }
    // "lines" = cosets of cyclic subgroups <v>; a coset of a cyclic group of order c holds
    // at most (c+1)/2 points of a reducible set if c is odd, (c+2)/2 if c is even
    // (Elsholtz-Roth, Prop. 7.1 with d = 1, applied to the coset).
    {
        map<vector<mask>, int> seen;
        for (int v = 1; v < n; v++) {
            auto dv = coord(v);
            mask H = 0; int c = 0; vector<int> q(d, 0);
            do { H |= bit(index(q)); c++; for (int j = 0; j < d; j++) q[j] = (q[j] + dv[j]) % mod[j]; } while (index(q) != 0);
            if (c < 3) continue;
            set<mask> lines;
            for (int a = 0; a < n; a++) { auto p = coord(a); mask L = 0; for (int i = 0; i < n; i++) if (H & bit(i)) { auto h = coord(i); vector<int> r(d); for (int j = 0; j < d; j++) r[j] = p[j] + h[j]; L |= bit(index(r)); } lines.insert(L); }
            seen[vector<mask>(lines.begin(), lines.end())] = (c % 2) ? (c + 1) / 2 : (c + 2) / 2;
        }
        for (auto &kv : seen) { dirs.push_back(kv.first); caps.push_back(kv.second); }
    }
    // extra subgroups with a known cap: arguments "sub=CAP:g1/g2/..." (generators as comma
    // lists).  CAP must be an upper bound for the size of a reducible subset of the
    // subgroup <g1,g2,...> (e.g. its exact M, computed by this program).  A coset of a
    // subgroup H is a translate of H, and translations preserve reducibility.
    int nargs = argc;
    for (int i = 3; i < argc; i++) {
        if (strncmp(argv[i], "sub=", 4)) {
            if (nargs != argc) { fprintf(stderr, "start points must come before the sub= arguments\n"); return 2; }
            continue;
        }
        if (nargs == argc) nargs = i;
        const char *colon = strchr(argv[i], ':');
        if (!colon || strspn(colon + 1, "0123456789,/") != strlen(colon + 1)) { fprintf(stderr, "bad argument %s: expected sub=CAP:g1/g2/... with non-negative coordinates\n", argv[i]); return 2; }
        int cap = atoi(argv[i] + 4); const char *q = colon + 1;
        vector<vector<int>> gens; vector<int> cur; int val = 0; bool have = false;
        for (;; q++) {
            if (*q >= '0' && *q <= '9') { val = val * 10 + (*q - '0'); have = true; continue; }
            if (have) { cur.push_back(val); val = 0; have = false; }
            if (*q == '/' || *q == 0) { if ((int)cur.size() != d) { fprintf(stderr, "bad generator in %s: expected %d coordinates\n", argv[i], d); return 2; } gens.push_back(cur); cur.clear(); }
            if (*q == 0) break;
        }
        mask H = bit(0); bool grew = true;
        while (grew) { grew = false; for (int a = 0; a < n; a++) if (H & bit(a)) for (auto &g : gens) { auto p = coord(a); for (int j = 0; j < d; j++) p[j] += g[j]; int b = index(p); if (!(H & bit(b))) { H |= bit(b); grew = true; } } }
        set<mask> cos;
        for (int a = 0; a < n; a++) { auto p = coord(a); mask L = 0; for (int h = 0; h < n; h++) if (H & bit(h)) { auto r = coord(h); for (int j = 0; j < d; j++) r[j] += p[j]; L |= bit(index(r)); } cos.insert(L); }
        dirs.push_back(vector<mask>(cos.begin(), cos.end())); caps.push_back(cap);
        fprintf(stderr, "subgroup of order %d, %zu cosets, cap %d\n", pc(H), cos.size(), cap);
    }
    argc = nargs;
    mask S0 = 0; vector<int> start;
    for (int i = 3; i < argc; i++) { int p = atoi(argv[i]); S0 |= bit(p); start.push_back(p); }
    // the start order must itself be valid
    { mask T = 0; for (int p : start) { if (midset(T) & bit(p)) { printf("NONE: start order invalid\n"); return 0; } T |= bit(p); } }
    vector<mask> level{S0};
    int size = pc(S0);
    vector<vector<mask>> history; history.push_back(level);
    while (true) {
        if (size >= K) {
            // reconstruct an addition order by walking back through the levels
            mask T = level[0]; vector<int> order;
            for (int lv = (int)history.size() - 2; lv >= 0; lv--) {
                bool done = false;
                for (int y = 0; y < n && !done; y++) if (T & bit(y)) {
                    mask P = T & ~bit(y);
                    if (binary_search(history[lv].begin(), history[lv].end(), P) && !(midset(P) & bit(y))) { order.push_back(y); T = P; done = true; }
                }
                if (!done) { fprintf(stderr, "reconstruction failed\n"); return 3; }
            }
            reverse(order.begin(), order.end());
            printf("FOUND size %d: start", size); for (int p : start) printf(" %d", p);
            printf(" then"); for (int y : order) printf(" %d", y); printf("\n");
            return 0;
        }
        vector<mask> next;
        for (mask S : level) {
            mask M = midset(S);
            mask A = ~(S | M) & ((n == 128) ? ~(mask)0 : (bit(n) - 1));
            for (int y = 0; y < n; y++) if (A & bit(y)) {
                mask T = S | bit(y);
                mask M2 = M; for (int i = 0; i < n; i++) if (S & bit(i)) M2 |= midm[i][y];
                mask A2 = ~(T | M2) & (bit(n) - 1);
                if (size + 1 + ub(T, A2) >= K) next.push_back(T);
            }
        }
        sort(next.begin(), next.end()); next.erase(unique(next.begin(), next.end()), next.end());
        size++;
        printf("level %d: %zu sets\n", size, next.size()); fflush(stdout);
        if (next.empty()) { printf("NONE: no reducible set with >= %d points extends the start set\n", K); return 0; }
        level.swap(next); history.push_back(level);
    }
}
