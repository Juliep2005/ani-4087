#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;
    long long v = 0, dz = 0;
    int n = 0;
    std::cin >> v >> dz;
    if (!(std::cin >> n)) n = 0;
    if (n == 0) {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }
    double x = 0.0, z = 0.0, distance = 0.0;
    for (int i = 1; i <= n; i++) {
        long long lacet, tangage, sx, sy, dt;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;
        const char* etat = "MARCHE";
        if (sx * sx + sy * sy < dz * dz) {
            etat = "ZONE_MORTE";
        } else {
            double la = lacet * PI / 180.0;
            double ta = tangage * PI / 180.0;
            // on laisse de côté la composante verticale
            double fx = -std::sin(la) * std::cos(ta);
            double fz = -std::cos(la) * std::cos(ta);
            double L = std::sqrt(fx * fx + fz * fz);
            if (L <= 0.0001) {
                etat = "VERTICAL";
            } else {
                fx /= L;
                fz /= L;
                double rx = -fz;
                double rz = fx;
                double a = std::sqrt((double)(sx * sx + sy * sy)) / 1000.0;
                double m = dz / 1000.0;
                double u = (a - m) / (1.0 - m);
                double d = v * u * dt / 1000.0;
                double nx = sx / (1000.0 * a);
                double ny = sy / (1000.0 * a);
                double px = (fx * ny + rx * nx) * d;
                double pz = (fz * ny + rz * nx) * d;
                x += px;
                z += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }
        std::printf("%d %lld %lld %s\n", i, std::llround(x), std::llround(z), etat);
    }
    std::printf("DISTANCE %lld\n", std::llround(distance));
    return 0;
}
