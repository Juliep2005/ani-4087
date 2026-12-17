#include <cstdio>
#include <iostream>
#include <vector>

struct Pt {
    long long x, z;
};

static long long croix(Pt a, Pt b, Pt c) {
    return (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
}

static int signe(long long v) {
    return v > 0 ? 1 : (v < 0 ? -1 : 0);
}

// c est-il sur le segment ab, en sachant qu'il est aligné avec a et b ?
static bool surSegment(Pt a, Pt b, Pt c) {
    long long minx = a.x < b.x ? a.x : b.x, maxx = a.x < b.x ? b.x : a.x;
    long long minz = a.z < b.z ? a.z : b.z, maxz = a.z < b.z ? b.z : a.z;
    return c.x >= minx && c.x <= maxx && c.z >= minz && c.z <= maxz;
}

// les deux segments se coupent ou se touchent, même par un bout
static bool secoupent(Pt a, Pt b, Pt c, Pt d) {
    int o1 = signe(croix(a, b, c));
    int o2 = signe(croix(a, b, d));
    int o3 = signe(croix(c, d, a));
    int o4 = signe(croix(c, d, b));
    if (o1 != o2 && o3 != o4) return true;
    if (o1 == 0 && surSegment(a, b, c)) return true;
    if (o2 == 0 && surSegment(a, b, d)) return true;
    if (o3 == 0 && surSegment(c, d, a)) return true;
    if (o4 == 0 && surSegment(c, d, b)) return true;
    return false;
}

int main() {
    long long e, sx, sz;
    std::cin >> e >> sx >> sz;
    int w = 0;
    std::cin >> w;
    std::vector<Pt> m1(w), m2(w);
    for (int i = 0; i < w; i++) {
        std::cin >> m1[i].x >> m1[i].z >> m2[i].x >> m2[i].z;
    }
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    const Pt cibles[3] = {{sx, sz}, {sx + e, sz}, {sx, sz + e}};
    long long precUn = 0, precTrois = 0;
    long long sautUn = 0, sautTrois = 0;

    for (int i = 1; i <= n; i++) {
        Pt a;
        std::cin >> a.x >> a.z;
        int b[3];
        for (int r = 0; r < 3; r++) {
            b[r] = 0;
            for (int j = 0; j < w; j++) {
                if (secoupent(a, cibles[r], m1[j], m2[j])) {
                    b[r] = 1;
                    break;
                }
            }
        }
        int b1 = b[0];
        int b3 = b[0] + b[1] + b[2];
        long long v1 = 1000 - 700 * b1;
        long long c1 = 1000 - 900 * b1;
        long long v3 = (2 * (3000 - 700 * b3) + 3) / 6; // arrondi au plus proche
        long long c3 = 1000 - 300 * b3;
        if (i > 1) {
            long long d1 = v1 > precUn ? v1 - precUn : precUn - v1;
            long long d3 = v3 > precTrois ? v3 - precTrois : precTrois - v3;
            if (d1 > sautUn) sautUn = d1;
            if (d3 > sautTrois) sautTrois = d3;
        }
        precUn = v1;
        precTrois = v3;
        std::printf("%d UN %d %lld %lld TROIS %d %lld %lld\n", i, b1, v1, c1, b3, v3, c3);
    }
    std::printf("SAUT_MAX UN %lld TROIS %lld\n", sautUn, sautTrois);
    return 0;
}
