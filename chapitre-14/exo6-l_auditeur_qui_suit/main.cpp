#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    const double PI = 3.14159265358979323846;
    long long hx, hy, hz, sx, sy, sz;
    std::cin >> hx >> hy >> hz >> sx >> sy >> sz;
    std::string mode;
    std::cin >> mode;
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    double vx = (sx - hx) / 100.0;
    double vy = (sy - hy) / 100.0;
    double vz = (sz - hz) / 100.0;
    double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    double att = 1.0 / std::max(dist, 1.0); // plancher d'un mètre

    std::set<std::pair<long long, long long> > couples;
    long long premier = 0;
    for (int i = 0; i < n; i++) {
        long long lacet;
        std::cin >> lacet;
        if (i == 0) premier = lacet;
        long long utilise = (mode == "FIGEE") ? premier : lacet;

        double g, d;
        if (sx == hx && sy == hy && sz == hz) {
            g = 1.0;
            d = 1.0;
        } else {
            double L = utilise * PI / 180.0;
            double c = (vx * std::cos(L) - vz * std::sin(L)) / dist;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }
        const char* cote = "INCERTAIN";
        if (d > 1.3 * g) cote = "DROITE";
        else if (g > 1.3 * d) cote = "GAUCHE";

        long long gi = std::llround(g * 1000.0);
        long long di = std::llround(d * 1000.0);
        couples.insert(std::make_pair(gi, di));
        std::printf("%lld %lld.%03lld %lld.%03lld %s\n", lacet, gi / 1000, gi % 1000,
                    di / 1000, di % 1000, cote);
    }
    std::printf("DIFFERENTES %d\n", (int)couples.size());
    return 0;
}
