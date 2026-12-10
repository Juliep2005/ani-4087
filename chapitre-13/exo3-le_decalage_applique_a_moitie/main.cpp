#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int n = 0;
    std::cin >> n;
    long long ox = 0, oz = 0;
    for (int i = 0; i < n; i++) {
        long long dx, dz;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }
    long long tx, ty, tz;
    std::cin >> tx >> ty >> tz;
    int m = 0;
    if (!(std::cin >> m)) m = 0;

    std::printf("DECALAGE %lld %lld\n", ox, oz);
    if (m == 0) {
        std::printf("AUCUN OBJET\n");
        return 0;
    }
    // la caméra est décalée dans les deux versions
    const long long cx = tx + ox, cy = ty, cz = tz + oz;
    std::vector<std::string> decroches;
    for (int i = 0; i < m; i++) {
        std::string nom, type;
        long long x, y, z;
        std::cin >> nom >> type >> x >> y >> z;
        long long jx, jy, jz; // version juste
        long long mx, my, mz; // version à moitié
        if (type == "S") {
            jx = x + ox; jy = y; jz = z + oz;
            mx = x; my = y; mz = z;
        } else {
            jx = x; jy = y; jz = z;
            mx = x; my = y; mz = z;
        }
        std::printf("%s JUSTE %lld %lld %lld MOITIE %lld %lld %lld\n", nom.c_str(),
                    jx - cx, jy - cy, jz - cz, mx - cx, my - cy, mz - cz);
        if (jx != mx || jy != my || jz != mz) decroches.push_back(nom);
    }
    if (decroches.empty()) {
        std::printf("DECROCHES AUCUN\n");
    } else {
        std::string ligne = "DECROCHES";
        for (const std::string& d : decroches) ligne += " " + d;
        std::printf("%s\n", ligne.c_str());
    }
    return 0;
}
