#include <cstdio>
#include <iostream>
#include <vector>

int main() {
    long long vmax, F, Pf, Po, hz;
    int n = 0;
    std::cin >> vmax >> F >> Pf >> Po >> hz;
    if (!(std::cin >> n)) n = 0;

    long long c = 0, maxi = 0;
    int assombries = 0;
    for (int i = 1; i <= n; i++) {
        long long vitesse;
        std::cin >> vitesse;
        if (vitesse > vmax) vitesse = vmax;
        long long cible = F * vitesse / vmax;
        if (cible > c) {
            c += Pf;
            if (c > cible) c = cible;
        } else if (cible < c) {
            c -= Po;
            if (c < cible) c = cible;
        }
        if (c > maxi) maxi = c;
        if (c > 0) assombries++;
        std::printf("%d %lld %lld\n", i, cible, c);
    }
    long long nf = (F + Pf - 1) / Pf;
    long long no = (F + Po - 1) / Po;
    std::printf("FERMETURE %lld IMAGES %lld MS\n", nf, nf * 1000 / hz);
    std::printf("OUVERTURE %lld IMAGES %lld MS\n", no, no * 1000 / hz);
    std::printf("MAX %lld IMAGES_ASSOMBRIES %d\n", maxi, assombries);
    return 0;
}
