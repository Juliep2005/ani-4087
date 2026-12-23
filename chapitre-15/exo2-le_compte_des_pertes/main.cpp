#include <cstdio>
#include <iostream>
#include <set>

int main() {
    long long I, B;
    int n = 0;
    std::cin >> I >> B;
    if (!(std::cin >> n)) {
        n = 0;
    }
    std::set<long long> vus;
    for (int i = 0; i < n; i++) {
        long long x;
        std::cin >> x;
        vus.insert(x);
    }
    long long r = (long long)vus.size();
    long long d = n - r;
    long long a = 0, p = 0, t = 0, m = 0, s = 0;
    if (n > 0) {
        a = *vus.rbegin() - *vus.begin() + 1;
        p = a - r;
        t = (20000 * p + a) / (2 * a); // centièmes, moitié vers le haut
        long long prec = *vus.begin();
        bool premier = true;
        for (long long x : vus) {
            if (!premier && x - prec - 1 > m) {
                m = x - prec - 1;
            }
            premier = false;
            prec = x;
        }
        s = (m + 1) * I;
    }
    std::printf("RECUS %lld\n", r);
    std::printf("DOUBLONS %lld\n", d);
    std::printf("ATTENDUS %lld\n", a);
    std::printf("PERDUS %lld\n", p);
    std::printf("TAUX %lld.%02lld\n", t / 100, t % 100);
    std::printf("RAFALE %lld\n", m);
    std::printf("SILENCE %lld\n", s);
    std::printf("VERDICT %s\n", (n > 0 && s > B) ? "FIGE" : "FLUIDE");
    return 0;
}
