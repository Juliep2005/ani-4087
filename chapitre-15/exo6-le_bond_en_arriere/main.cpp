#include <cstdio>
#include <iostream>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    bool aSans = false, aAvec = false;
    long long dernierNumSans = 0, dernierNumAvec = 0;
    long long dernierXSans = 0, dernierXAvec = 0;
    int bondsSans = 0, bondsAvec = 0;
    long long reculSans = 0, reculAvec = 0;
    long long plusGrand = -1;
    int desordre = 0, jetes = 0;

    for (int i = 1; i <= n; i++) {
        long long num, x;
        std::cin >> num >> x;
        if (plusGrand >= 0 && num < plusGrand) {
            desordre++;
        }
        if (num > plusGrand) {
            plusGrand = num;
        }

        // récepteur SANS : applique tout
        if (aSans) {
            if (num < dernierNumSans) {
                bondsSans++;
            }
            if (dernierXSans - x > reculSans) {
                reculSans = dernierXSans - x;
            }
        }
        aSans = true;
        dernierNumSans = num;
        dernierXSans = x;

        // récepteur AVEC : jette ce qui est strictement plus vieux que le dernier appliqué
        if (!aAvec || num >= dernierNumAvec) {
            if (aAvec) {
                if (num < dernierNumAvec) {
                    bondsAvec++;
                }
                if (dernierXAvec - x > reculAvec) {
                    reculAvec = dernierXAvec - x;
                }
            }
            aAvec = true;
            dernierNumAvec = num;
            dernierXAvec = x;
            std::printf("%d %lld SANS %lld AVEC %lld\n", i, num, x, x);
        } else {
            jetes++;
            std::printf("%d %lld SANS %lld AVEC JETE\n", i, num, x);
        }
    }
    std::printf("BONDS SANS %d AVEC %d\n", bondsSans, bondsAvec);
    std::printf("RECUL_MAX SANS %lld AVEC %lld\n", reculSans, reculAvec);
    std::printf("DESORDRE %d SUR %d\n", desordre, n);
    std::printf("JETES %d\n", jetes);
    return 0;
}
