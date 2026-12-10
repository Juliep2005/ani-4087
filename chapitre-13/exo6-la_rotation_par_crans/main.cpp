#include <cstdio>
#include <iostream>

int main() {
    long long seuil, cran;
    int n = 0;
    std::cin >> seuil >> cran;
    if (!(std::cin >> n)) n = 0;
    if (n == 0) {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }
    bool arme = false;
    long long cumul = 0;
    int crans = 0, sansArmement = 0;
    for (int i = 1; i <= n; i++) {
        long long a;
        std::cin >> a;
        long long absA = a < 0 ? -a : a;
        long long pivot = 0;
        if (absA > seuil) sansArmement++;
        if (!arme && absA > seuil) {
            pivot = a > 0 ? cran : -cran;
            arme = true;
            crans++;
        } else if (arme && 2 * absA < seuil) {
            arme = false;
        }
        cumul += pivot;
        long long lacet = ((cumul % 360) + 360) % 360;
        std::printf("%d %lld %lld\n", i, pivot, lacet);
    }
    std::printf("CRANS %d SANS_ARMEMENT %d\n", crans, sansArmement);
    return 0;
}
