#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;
    long long L, c;
    std::cin >> L >> c;
    long long px, pz, nx, nz, h;
    std::cin >> px >> pz >> nx >> nz >> h;
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    const double D = (double)L / (double)c; // pixels par degré
    int lisibles = 0;
    bool retenu = false;
    double dMax = 0.0;

    for (int i = 1; i <= n; i++) {
        long long x, z;
        std::cin >> x >> z;
        long long vx = x - px, vz = z - pz;
        if (vx * nx + vz * nz <= 0) {
            std::printf("%d DOS\n", i);
            continue;
        }
        long long carre = vx * vx + vz * vz;
        if (carre < 250000) {
            std::printf("%d %lld TROP_PRES\n", i, std::llround(std::sqrt((double)carre)));
            continue;
        }
        double d = std::sqrt((double)carre);
        double a = 2.0 * std::atan(h / (2.0 * d)) * 180.0 / PI;
        double p = a * D;
        const char* verdict = "LISIBLE";
        if (p < 12.0) verdict = "ILLISIBLE";
        else if (p < 20.0) verdict = "PENIBLE";
        else lisibles++;
        if (!retenu || d > dMax) {
            dMax = d;
            retenu = true;
        }
        std::printf("%d %lld %.1f %s\n", i, std::llround(d), p, verdict);
    }
    std::printf("LISIBLE %d SUR %d\n", lisibles, n);
    if (!retenu) {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    } else {
        double A = 20.0 / D; // degrés couverts par vingt pixels
        double m = 2.0 * dMax * std::tan(A * PI / 180.0 / 2.0);
        std::printf("HAUTEUR_MIN %lld\n", (long long)std::ceil(m));
    }
    return 0;
}
