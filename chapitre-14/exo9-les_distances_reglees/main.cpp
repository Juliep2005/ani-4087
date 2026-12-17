#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static double borne(double g) {
    if (g < 0.0) return 0.0;
    if (g > 1.0) return 1.0;
    return g;
}

int main() {
    int k = 0;
    std::cin >> k;
    std::vector<std::string> modeles(k);
    std::vector<double> mins(k), maxs(k), chutes(k);
    for (int i = 0; i < k; i++) {
        double mn, mx, r;
        std::cin >> modeles[i] >> mn >> mx >> r;
        mins[i] = mn;
        maxs[i] = mx;
        chutes[i] = r / 100.0; // pas de division entière
    }
    int n = 0;
    if (!(std::cin >> n)) n = 0;
    std::vector<long long> dist(n);
    for (int j = 0; j < n; j++) std::cin >> dist[j];

    for (int i = 0; i < k; i++) {
        const double mn = mins[i], mx = maxs[i], c = chutes[i];
        long long plus = 0, moins = 0;
        for (int j = 0; j < n; j++) {
            double d = (double)dist[j];
            double g = 1.0;
            if (modeles[i] == "INVERSE") {
                if (d < mn) g = 1.0;
                else if (d > mx) g = 0.0;
                else g = mn / (mn + c * (d - mn));
            } else if (modeles[i] == "LINEAIRE") {
                if (mx == mn) g = (d <= mn) ? 1.0 : 0.0;
                else g = borne(1.0 - c * (d - mn) / (mx - mn));
            } else if (modeles[i] == "EXPONENTIEL") {
                if (d < mn) g = 1.0;
                else g = borne(std::pow(d / mn, -c));
            }
            long long gi = std::llround(g * 1000.0);
            if (j == 0 || gi > plus) plus = gi;
            if (j == 0 || gi < moins) moins = gi;
            std::printf("%d %lld %lld.%03lld\n", i + 1, dist[j], gi / 1000, gi % 1000);
        }
        long long e = (n == 0) ? 0 : plus - moins;
        std::printf("%d ECART %lld.%03lld\n", i + 1, e / 1000, e % 1000);
    }
    return 0;
}
