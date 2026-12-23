#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static void caracteristiques(const std::string& nom, long long& taille, long long& align) {
    taille = 1;
    align = 1;
    if (nom == "U8" || nom == "BOOL") {
        taille = 1;
        align = 1;
    } else if (nom == "U16") {
        taille = 2;
        align = 2;
    } else if (nom == "U32" || nom == "F32") {
        taille = 4;
        align = 4;
    } else if (nom == "F64") {
        taille = 8;
        align = 8;
    } else if (nom == "VEC3") {
        taille = 12;
        align = 4;
    } else if (nom == "QUAT") {
        taille = 16;
        align = 4;
    } else if (nom == "POSE") {
        taille = 28;
        align = 4;
    }
}

int main() {
    int k = 0;
    if (!(std::cin >> k)) {
        k = 0;
    }
    std::vector<std::string> noms(k);
    for (int i = 0; i < k; i++) {
        std::cin >> noms[i];
    }

    long long fin = 0, brut = 0, maxAlign = 1;
    for (int i = 0; i < k; i++) {
        long long taille, align;
        caracteristiques(noms[i], taille, align);
        long long debut = (fin + align - 1) / align * align;
        std::printf("%d %s %lld\n", i + 1, noms[i].c_str(), debut);
        fin = debut + taille;
        brut += taille;
        if (align > maxAlign) {
            maxAlign = align;
        }
    }
    long long s = 0;
    if (k > 0) {
        s = (fin + maxAlign - 1) / maxAlign * maxAlign;
    }
    std::printf("BRUT %lld\n", brut);
    std::printf("STRUCTURE %lld\n", s);
    std::printf("DATAGRAMME %lld\n", s + 28);

    int l = 0;
    if (!(std::cin >> l)) {
        l = 0;
    }
    for (int i = 0; i < l; i++) {
        long long P, H;
        std::cin >> P >> H;
        long long o = s * P * H;
        long long dixiemes = (o * 10 + 512) / 1024;
        std::printf("%lld %lld %lld %lld.%lld\n", P, H, o, dixiemes / 10, dixiemes % 10);
    }
    return 0;
}
