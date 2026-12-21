// Brute-force cross-check of slices.cpp for K = 27 in G = Z/3 x Z/3 x Z/9, written
// separately: no automorphisms, no incremental search, and reducibility tested straight
// from the definition on the whole 27-point set.
//
// A reducible set with 27 points has a 9-point cap in each of the three cosets of
// H = {x : 3x = 0}.  The translations by H fix every coset, so A0 is taken up to
// translation (the cap containing the smallest possible mask in its translation class).
// All triples (A0, A1, A2) of 9-point caps are tested.
// usage: slices_check [threads [control-only]]
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <vector>
#ifdef _OPENMP
#include <omp.h>
#else
static void omp_set_num_threads(int) {}   // built without OpenMP: single thread
#endif
typedef unsigned __int128 u128;
static int P[81][3];
static int id(int a, int b, int c) { return ((a % 3 + 3) % 3) * 27 + ((b % 3 + 3) % 3) * 9 + ((c % 9 + 9) % 9); }
static bool has(u128 S, int i) { return (S >> i) & 1; }
static bool is_reducible(u128 S) {
    for (;;) {
        if (!S) return true;
        int victim = -1;
        for (int y = 0; y < 81 && victim < 0; y++) if (has(S, y)) {
            bool mid = false;
            for (int x = 0; x < 81 && !mid; x++) if (has(S, x)) for (int z = x + 1; z < 81; z++) if (has(S, z))
                if ((P[x][0] + P[z][0] - 2 * P[y][0]) % 3 == 0 && (P[x][1] + P[z][1] - 2 * P[y][1]) % 3 == 0 && (P[x][2] + P[z][2] - 2 * P[y][2] + 18) % 9 == 0) { mid = true; break; }
            if (!mid) victim = y;
        }
        if (victim < 0) return false;
        S &= ~(((u128)1) << victim);
    }
}
int main(int argc, char **argv) {
    if (argc > 1) omp_set_num_threads(atoi(argv[1]));
    for (int i = 0; i < 81; i++) { P[i][0] = i / 27; P[i][1] = (i / 9) % 3; P[i][2] = i % 9; }
    {   // positive control: the 26 points of data/reducible/Z3xZ3xZ9_26.json are reducible,
        // and adding any 27th point breaks it
        static const int C[26][3] = {{0,2,8},{2,1,1},{0,1,8},{1,1,1},{1,2,3},{2,2,6},{0,2,1},{0,0,2},{1,1,6},{1,2,4},{1,0,3},{2,0,7},{1,2,5},{2,0,8},{0,1,3},{1,0,2},{0,1,6},{1,1,2},{1,1,7},{1,2,7},{0,0,0},{2,1,2},{2,1,3},{2,1,7},{2,2,1},{2,2,8}};
        u128 S = 0; for (auto &c : C) S |= ((u128)1) << id(c[0], c[1], c[2]);
        int ext = 0; for (int i = 0; i < 81; i++) if (!has(S, i) && is_reducible(S | (((u128)1) << i))) ext++;
        printf("control: 26-point certificate reducible: %s, reducible one-point extensions: %d\n", is_reducible(S) ? "yes" : "NO", ext);
    }
    if (argc > 2) return 0;
    // 9-point caps of each coset: all 9-subsets of the 27 points with no x + z = 2y
    std::vector<u128> caps[3];
    for (int k = 0; k < 3; k++) {
        std::vector<int> pts; for (int i = 0; i < 81; i++) if (P[i][2] % 3 == k) pts.push_back(i);
        std::vector<int> ch;
        // depth-first choice of 9 points in increasing order, rejecting any 3-term progression
        struct R { static void go(const std::vector<int> &pts, std::vector<int> &ch, int from, std::vector<u128> &out) {
            if (ch.size() == 9) { u128 S = 0; for (int p : ch) S |= ((u128)1) << p; out.push_back(S); return; }
            for (int t = from; t < 27; t++) { int y = pts[t]; bool ok = true;
                for (size_t a = 0; a < ch.size() && ok; a++) for (size_t b = a + 1; b < ch.size() && ok; b++) {
                    int q[3] = {ch[a], ch[b], y};
                    for (int r = 0; r < 3 && ok; r++) { int m = q[r], x = q[(r + 1) % 3], z = q[(r + 2) % 3];
                        if ((P[x][0] + P[z][0] - 2 * P[m][0]) % 3 == 0 && (P[x][1] + P[z][1] - 2 * P[m][1]) % 3 == 0 && (P[x][2] + P[z][2] - 2 * P[m][2] + 18) % 9 == 0) ok = false; }
                }
                if (ok) { ch.push_back(y); go(pts, ch, t + 1, out); ch.pop_back(); }
            } } };
        R::go(pts, ch, 0, caps[k]);
    }
    printf("9-point caps per coset: %zu %zu %zu\n", caps[0].size(), caps[1].size(), caps[2].size());
    // translation classes of caps of C_0
    std::vector<u128> reps; std::set<u128> seen;
    for (u128 S : caps[0]) if (!seen.count(S)) {
        reps.push_back(S);
        for (int h = 0; h < 81; h++) if (P[h][2] % 3 == 0) { u128 T = 0; for (int i = 0; i < 81; i++) if (has(S, i)) T |= ((u128)1) << id(P[i][0] + P[h][0], P[i][1] + P[h][1], P[i][2] + P[h][2]); seen.insert(T); }
    }
    printf("translation classes of 9-point caps of C_0: %zu\n", reps.size());
    long long good = 0, tested = 0;
    for (size_t r = 0; r < reps.size(); r++) {
        #pragma omp parallel for schedule(dynamic, 4) reduction(+:good, tested)
        for (size_t i = 0; i < caps[1].size(); i++) for (size_t j = 0; j < caps[2].size(); j++) { tested++; if (is_reducible(reps[r] | caps[1][i] | caps[2][j])) good++; }
        fprintf(stderr, "class %zu/%zu done, reducible so far: %lld\n", r + 1, reps.size(), good);
    }
    printf("triples tested: %lld, reducible: %lld\n", tested, good);
    return 0;
}
