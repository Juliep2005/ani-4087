#include <cmath>
#include <cstdio>
#include <iostream>

// racine carrée entière, arrondie vers le bas
static long long racine(long long v) {
    long long r = (long long)std::sqrt((double)v);
    while (r * r > v) r--;
    while ((r + 1) * (r + 1) <= v) r++;
    return r;
}

static const char* cote(long long vx, long long vz, long long k) {
    static const long long droite[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    long long R = vx * droite[k][0] + vz * droite[k][1];
    if (R > 0) return "DROITE";
    if (R < 0) return "GAUCHE";
    return "AXE";
}

int main() {
    long long sx, sz;
    std::cin >> sx >> sz;
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    long long ox = 0, oz = 0;   // décalage de monde
    long long ecartMax = 0;
    for (int t = 1; t <= n; t++) {
        long long hx, hz, k, mx, mz;
        std::cin >> hx >> hz >> k >> mx >> mz;
        ox += mx;
        oz += mz;
        k = ((k % 4) + 4) % 4;

        // l'auditeur avec : position de la tête plus le décalage
        long long ax = hx + ox, az = hz + oz;
        // l'auditeur sans : la position de la tête seule, c'est l'oubli
        long long bx = hx, bz = hz;

        long long avx = sx - ax, avz = sz - az;
        long long svx = sx - bx, svz = sz - bz;
        long long dAvec = racine(avx * avx + avz * avz);
        long long dSans = racine(svx * svx + svz * svz);
        long long ecart = dAvec - dSans;
        if (ecart < 0) ecart = -ecart;
        if (ecart > ecartMax) ecartMax = ecart;

        std::printf("%d AVEC %lld %s SANS %lld %s\n", t, dAvec, cote(avx, avz, k), dSans,
                    cote(svx, svz, k));
    }
    std::printf("ECART_MAX %lld\n", ecartMax);
    return 0;
}
