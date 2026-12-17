#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;
    long long L, C;
    std::cin >> L >> C;
    int n = 0;
    if (!(std::cin >> n)) n = 0;

    const double D = (double)L / (double)C; // pixels par degré, sans arrondi
    const double A = 20.0 / D;              // angle couvert par vingt pixels
    int lisibles = 0;

    for (int i = 0; i < n; i++) {
        long long h, d;
        std::cin >> h >> d;
        double a = 2.0 * std::atan((double)h / (2.0 * (double)d)) * 180.0 / PI;
        double p = a * D;
        const char* verdict = "LISIBLE";
        if (p < 12.0) verdict = "ILLISIBLE";
        else if (p < 20.0) verdict = "PENIBLE";
        else lisibles++;
        double m = 2.0 * (double)d * std::tan(A * PI / 180.0 / 2.0);
        std::printf("%lld %lld %.1f %s %lld\n", h, d, p, verdict, (long long)std::ceil(m));
    }
    std::printf("LISIBLES %d SUR %d\n", lisibles, n);
    return 0;
}
