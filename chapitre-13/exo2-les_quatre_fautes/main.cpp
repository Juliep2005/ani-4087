#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

int main() {
    const double PI = 3.14159265358979323846;
    long long v = 0;
    int n = 0;
    std::cin >> v;
    if (!(std::cin >> n)) n = 0;
    if (n == 0) {
        std::printf("AUCUNE POSE\n");
        return 0;
    }
    int cPlonge = 0, cMonte = 0, cLent = 0, cRoule = 0, cGarde = 0;
    for (int i = 1; i <= n; i++) {
        long long lacet, tangage, roulis;
        std::cin >> lacet >> tangage >> roulis;
        double la = lacet * PI / 180.0;
        double ta = tangage * PI / 180.0;
        double ro = roulis * PI / 180.0;
        double fx = -std::cos(ta) * std::sin(la);
        double fy = std::sin(ta);
        double fz = -std::cos(ta) * std::cos(la);
        double ry = std::sin(ro) * std::cos(ta);
        double plat = std::sqrt(fx * fx + fz * fz);

        long long vy = std::llround(v * fy);
        long long h = std::llround(v * plat);
        long long ly = std::llround(v * ry);

        std::string s;
        if (vy < 0) { s += " PLONGE"; cPlonge++; }
        if (vy > 0) { s += " MONTE"; cMonte++; }
        if (h < v) { s += " LENT"; cLent++; }
        if (ly != 0) { s += " ROULE"; cRoule++; }
        if (plat <= 0.0001) { s += " GARDE"; cGarde++; }
        if (s.empty()) s = " AUCUNE";
        std::printf("%d %lld %lld %lld%s\n", i, vy, h, ly, s.c_str());
    }
    std::printf("PLONGE %d MONTE %d LENT %d ROULE %d GARDE %d\n",
                cPlonge, cMonte, cLent, cRoule, cGarde);
    return 0;
}
