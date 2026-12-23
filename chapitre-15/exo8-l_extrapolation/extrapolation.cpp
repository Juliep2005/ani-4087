#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    double B, D, W;
    std::cin >> B >> D >> W;
    double t1, x1, t2, x2;
    std::cin >> t1 >> x1 >> t2 >> x2;
    int m = 0;
    if (!(std::cin >> m)) {
        m = 0;
    }

    const double v = (x2 - x1) / (t2 - t1); // millimètres par milliseconde, en virgule
    int dehorsSans = 0, dehorsAvec = 0;
    for (int i = 0; i < m; i++) {
        double u;
        std::cin >> u;
        double e = u - t2;
        long long xs = std::llround(x2 + v * e);
        const char* es = std::fabs((double)xs) > W ? "DEHORS" : "DEDANS";
        if (es[2] == 'H') {
            dehorsSans++;
        }
        std::printf("%lld SANS %lld %s ", (long long)u, xs, es);
        if (e > D) {
            std::printf("AVEC ABSENT\n");
        } else {
            long long xa = std::llround(x2 + v * std::min(e, B));
            const char* ea = std::fabs((double)xa) > W ? "DEHORS" : "DEDANS";
            if (ea[2] == 'H') {
                dehorsAvec++;
            }
            std::printf("AVEC %lld %s\n", xa, ea);
        }
    }
    std::printf("DEHORS SANS %d AVEC %d\n", dehorsSans, dehorsAvec);
    return 0;
}
