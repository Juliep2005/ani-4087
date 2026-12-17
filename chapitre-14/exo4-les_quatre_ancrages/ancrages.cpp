#include <cstdio>
#include <iostream>

struct Vec {
    long long x, z;
};

// tourne un décalage local de k quarts de tour
static Vec tourne(long long a, long long b, long long k) {
    switch (k) {
        case 0: return {a, b};
        case 1: return {b, -a};
        case 2: return {-a, -b};
        default: return {-b, a};
    }
}

static long long quarts(long long k) {
    return ((k % 4) + 4) % 4;
}

static const char* etat(Vec tete, long long lacet, Vec panneau) {
    static const long long avant[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    static const long long droite[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    long long vx = panneau.x - tete.x;
    long long vz = panneau.z - tete.z;
    long long F = vx * avant[lacet][0] + vz * avant[lacet][1];
    long long G = vx * droite[lacet][0] + vz * droite[lacet][1];
    long long absG = G < 0 ? -G : G;
    if (F > 0 && absG <= F) return "VU";
    return "HORS";
}

int main() {
    long long mx, mz, bx, bz, tx, tz, ax, az;
    std::cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az;
    int n = 0;
    if (!(std::cin >> n)) n = 0;
    int vu[4] = {0, 0, 0, 0};

    for (int t = 1; t <= n; t++) {
        long long hx, hz, hk, px, pz, pk;
        std::cin >> hx >> hz >> hk >> px >> pz >> pk;
        hk = quarts(hk);
        pk = quarts(pk);
        Vec tete = {hx, hz};

        Vec monde = {mx, mz};
        Vec corps = {hx + bx, hz + bz}; // suit la position de la tête, jamais son lacet
        Vec dm = tourne(ax, az, pk);    // le décalage de la main tourne avec la main
        Vec main = {px + dm.x, pz + dm.z};
        Vec dt = tourne(tx, tz, hk);    // celui de la tête tourne avec la tête
        Vec tetePanneau = {hx + dt.x, hz + dt.z};

        const char* noms[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
        Vec pos[4] = {monde, corps, main, tetePanneau};
        for (int i = 0; i < 4; i++) {
            const char* e = etat(tete, hk, pos[i]);
            if (e[0] == 'V') vu[i]++;
            std::printf("%d %s %lld %lld %s\n", t, noms[i], pos[i].x, pos[i].z, e);
        }
    }
    std::printf("VU MONDE %d CORPS %d MAIN %d TETE %d\n", vu[0], vu[1], vu[2], vu[3]);
    return 0;
}
