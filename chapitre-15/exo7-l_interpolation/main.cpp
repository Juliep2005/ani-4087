#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Pose {
    long long t, x, l;
};

static double ramene(double l) {
    l = std::fmod(l, 360.0);
    if (l < 0) {
        l += 360.0;
    }
    return l;
}

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<Pose> p(n);
    for (int i = 0; i < n; i++) {
        std::cin >> p[i].t >> p[i].x >> p[i].l;
    }
    int m = 0;
    if (!(std::cin >> m)) {
        m = 0;
    }

    double sautBrut = 0.0, sautLisse = 0.0;
    double precBrut = 0.0, precLisse = 0.0;
    for (int k = 0; k < m; k++) {
        long long u;
        std::cin >> u;
        // BRUT : la dernière pose reçue à l'instant u
        int ib = 0;
        for (int i = 0; i < n; i++) {
            if (p[i].t <= u) {
                ib = i;
            }
        }
        double xb = (double)p[ib].x;
        long long lb = p[ib].l;

        double x, l;
        if (u <= p[0].t) {
            x = (double)p[0].x;
            l = (double)p[0].l;
        } else if (u >= p[n - 1].t) {
            x = (double)p[n - 1].x;
            l = (double)p[n - 1].l;
        } else {
            int j = 0;
            while (j + 1 < n && p[j + 1].t <= u) {
                j++;
            }
            const Pose& A = p[j];
            const Pose& Bp = p[j + 1];
            double f = (double)(u - A.t) / (double)(Bp.t - A.t);
            x = A.x + f * (double)(Bp.x - A.x);
            long long e = (((Bp.l - A.l + 540) % 360) + 360) % 360 - 180;
            l = ramene(A.l + f * (double)e);
        }
        if (k > 0) {
            double db = std::fabs(xb - precBrut);
            double dl = std::fabs(x - precLisse);
            if (db > sautBrut) {
                sautBrut = db;
            }
            if (dl > sautLisse) {
                sautLisse = dl;
            }
        }
        precBrut = xb;
        precLisse = x;
        std::printf("%lld BRUT %lld %lld LISSE %.1f %.1f\n", u, p[ib].x, lb, x, l);
    }
    std::printf("SAUT_MAX BRUT %.1f LISSE %.1f\n", sautBrut, sautLisse);
    return 0;
}
