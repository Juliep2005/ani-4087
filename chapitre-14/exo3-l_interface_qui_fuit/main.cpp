#include <cstdio>
#include <iostream>

int main() {
    long long A, T;
    int k = 0;
    std::cin >> A >> T;
    if (!(std::cin >> k)) k = 0;

    long long lacetM = 0, lacetT = 0;
    long long ecartM = A, ecartT = A;
    int luM = -1, luT = -1;

    for (int t = 0; t <= k; t++) {
        if (t > 0) {
            // un pas égal à la moitié de l'écart, au moins 1 si l'écart n'est pas nul
            long long pasM = ecartM / 2;
            if (pasM == 0 && ecartM != 0) pasM = ecartM > 0 ? 1 : -1;
            long long pasT = ecartT / 2;
            if (pasT == 0 && ecartT != 0) pasT = ecartT > 0 ? 1 : -1;
            lacetM += pasM;
            lacetT += pasT;
            ecartM = A - lacetM; // ancré au monde
            ecartT = A;          // ancré à la tête : l'écart ne bouge jamais
        }
        long long absM = ecartM < 0 ? -ecartM : ecartM;
        long long absT = ecartT < 0 ? -ecartT : ecartT;
        if (luM < 0 && absM <= T) luM = t;
        if (luT < 0 && absT <= T) luT = t;
        std::printf("%d %lld %lld %lld %lld\n", t, lacetM, ecartM, lacetT, ecartT);
    }
    if (luM < 0) std::printf("MONDE JAMAIS\n"); else std::printf("MONDE LU %d\n", luM);
    if (luT < 0) std::printf("TETE JAMAIS\n"); else std::printf("TETE LU %d\n", luT);
    return 0;
}
