#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

struct V {
    double x, y, z;
};

static V croix(V p, V q) {
    return {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
}

// tourne v par le quaternion (x, y, z, w)
static V tourne(V v, double x, double y, double z, double w) {
    V u = {x, y, z};
    V c1 = croix(u, v);
    V c2 = croix(u, c1);
    return {v.x + 2 * w * c1.x + 2 * c2.x, v.y + 2 * w * c1.y + 2 * c2.y,
            v.z + 2 * w * c1.z + 2 * c2.z};
}

static long long mille(double v) {
    return std::llround(v * 1000.0);
}

int main() {
    const double PI = 3.14159265358979323846;
    std::string mode;
    int n = 0;
    std::cin >> mode;
    if (!(std::cin >> n)) {
        n = 0;
    }
    int erreurs = 0;
    for (int i = 1; i <= n; i++) {
        long long a, b;
        std::cin >> a >> b;
        double ha = a * PI / 180.0 / 2.0;
        double hb = b * PI / 180.0 / 2.0;
        double x = std::cos(ha) * std::sin(hb);
        double y = std::sin(ha) * std::cos(hb);
        double z = -std::sin(ha) * std::sin(hb);
        double w = std::cos(ha) * std::cos(hb);

        double rx = x, ry = y, rz = z, rw = w;
        if (mode == "WXYZ") {
            // le récepteur prend le premier nombre pour w, puis x, y, z
            rw = x;
            rx = y;
            ry = z;
            rz = w;
        }
        const V avant = {0, 0, -1};
        const V haut = {0, 1, 0};
        V a1 = tourne(avant, x, y, z, w), h1 = tourne(haut, x, y, z, w);
        V a2 = tourne(avant, rx, ry, rz, rw), h2 = tourne(haut, rx, ry, rz, rw);
        long long e[6] = {mille(a1.x), mille(a1.y), mille(a1.z),
                          mille(h1.x), mille(h1.y), mille(h1.z)};
        long long r[6] = {mille(a2.x), mille(a2.y), mille(a2.z),
                          mille(h2.x), mille(h2.y), mille(h2.z)};
        bool avantEgal = e[0] == r[0] && e[1] == r[1] && e[2] == r[2];
        bool hautEgal = e[3] == r[3] && e[4] == r[4] && e[5] == r[5];
        const char* verdict = "JUSTE";
        if (!avantEgal) {
            verdict = "FAUX";
        } else if (!hautEgal) {
            verdict = "RENVERSE";
        }
        if (!avantEgal || !hautEgal) {
            erreurs++;
        }
        std::printf("%d ENVOYE %lld %lld %lld %lld %lld %lld\n", i, e[0], e[1], e[2], e[3], e[4],
                    e[5]);
        std::printf("%d RECU %lld %lld %lld %lld %lld %lld %s\n", i, r[0], r[1], r[2], r[3], r[4],
                    r[5], verdict);
    }
    std::printf("ERREURS %d SUR %d\n", erreurs, n);
    return 0;
}
