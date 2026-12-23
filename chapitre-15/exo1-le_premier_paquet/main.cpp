#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    unsigned long long M = 0;
    int n = 0;
    std::cin >> M;
    if (!(std::cin >> n)) {
        n = 0;
    }
    int recus = 0, soi = 0, invalides = 0;
    for (int i = 1; i <= n; i++) {
        int taille = 0;
        std::cin >> taille;
        std::vector<unsigned long long> octets(taille);
        for (int j = 0; j < taille; j++) {
            std::string h;
            std::cin >> h;
            octets[j] = std::stoull(h, nullptr, 16);
        }
        if (taille != 8) {
            invalides++;
            std::printf("%d INVALIDE\n", i);
            continue;
        }
        // l'octet de tête est le plus significatif
        unsigned long long id = 0, compteur = 0;
        for (int j = 0; j < 4; j++) {
            id = id * 256 + octets[j];
            compteur = compteur * 256 + octets[4 + j];
        }
        if (id == M) {
            soi++;
            std::printf("%d SOI\n", i);
        } else {
            recus++;
            std::printf("%d %llu %llu\n", i, id, compteur);
        }
    }
    std::printf("RECUS %d SOI %d INVALIDES %d\n", recus, soi, invalides);
    return 0;
}
