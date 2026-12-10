#include <cstdio>
#include <iostream>

int main() {
    long long L, px, pz;
    int n = 0;
    std::cin >> L >> px >> pz;
    if (!(std::cin >> n)) n = 0;

    bool tenue = false;      // la gâchette était-elle tenue à l'image d'avant ?
    bool valide = false;     // le dernier point visé est-il valide ?
    long long cx = 0, cz = 0; // dernier point visé
    int sauts = 0;

    for (int i = 1; i <= n; i++) {
        long long g, ox, oy, oz, dx, dy, dz;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;
        if (g == 1) {
            if (dy >= 0) {
                valide = false;
                std::printf("%d VISE HORS\n", i);
            } else {
                long long x = ox + (dx * oy) / (-dy);
                long long z = oz + (dz * oy) / (-dy);
                if (x >= -L && x <= L && z >= -L && z <= L) {
                    valide = true;
                    cx = x;
                    cz = z;
                    std::printf("%d VISE %lld %lld\n", i, x, z);
                } else {
                    valide = false;
                    std::printf("%d VISE HORS\n", i);
                }
            }
        } else if (tenue) {
            if (valide) {
                px = cx;
                pz = cz;
                sauts++;
                std::printf("%d SAUT %lld %lld\n", i, px, pz);
            } else {
                std::printf("%d ANNULE\n", i);
            }
            valide = false;
        }
        tenue = (g == 1);
    }
    std::printf("POSITION %lld %lld\n", px, pz);
    std::printf("SAUTS %d\n", sauts);
    return 0;
}
