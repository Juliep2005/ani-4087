#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    long long M;
    std::string mode;
    std::cin >> M >> mode;
    long long ex, ey, ez;
    std::cin >> ex >> ey >> ez;
    int c = 1;
    std::cin >> c;
    std::vector<std::string> couleurs(c);
    for (int i = 0; i < c; i++) {
        std::cin >> couleurs[i];
    }
    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    static const long long avant[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    static const long long droite[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};

    std::map<long long, int> rangs;
    int dessines = 0;
    bool uni = false;
    for (int i = 0; i < n; i++) {
        long long id, hx, hy, hz, k;
        std::cin >> id >> hx >> hy >> hz >> k;
        if (mode == "FILTRE" && id == M) {
            std::printf("%lld SOI IGNORE\n", id);
            continue;
        }
        if (rangs.find(id) == rangs.end()) {
            int r = (int)rangs.size();
            rangs[id] = r;
        }
        k = ((k % 4) + 4) % 4;
        dessines++;
        const std::string& couleur = couleurs[rangs[id] % c];
        std::printf("%lld COULEUR %s REGARD %lld %lld %lld\n", id, couleur.c_str(),
                    hx + 100 * avant[k][0], hy, hz + 100 * avant[k][1]);

        long long vx = ex - hx, vy = ey - hy, vz = ez - hz;
        long long G = vx * droite[k][0] + vz * droite[k][1];
        long long F = vx * avant[k][0] + vz * avant[k][1];
        if (-90 < G && G < 90 && -110 < vy && vy < 110 && -100 < F && F < 100) {
            uni = true;
        }
    }
    std::printf("DESSINES %d CUBES %d\n", dessines, 3 * dessines);
    std::printf("ECRAN %s\n", uni ? "UNI" : "NORMAL");
    return 0;
}
