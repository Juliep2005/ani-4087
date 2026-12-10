#include <cstdio>
#include <iostream>

int main() {
    long long v, borne, remplacement, t0;
    int n = 0;
    std::cin >> v >> borne >> remplacement >> t0;
    if (!(std::cin >> n)) n = 0;
    if (n == 0) {
        std::printf("AUCUNE IMAGE\n");
        return 0;
    }
    long long precedent = t0;
    long long distSans = 0, distAvec = 0;
    long long sautSans = 0, sautAvec = 0;
    int imageSans = 0, imageAvec = 0;
    int remplaces = 0;
    for (int i = 1; i <= n; i++) {
        long long t, p;
        std::cin >> t >> p;
        long long pas = t - precedent;
        precedent = t;

        long long pasBorne = pas;
        if (pas < 0 || pas > borne) {
            pasBorne = remplacement;
            remplaces++;
        }
        long long depSans = v * pas * p;
        long long depAvec = v * pasBorne * p;
        distSans += depSans;
        distAvec += depAvec;

        long long aSans = depSans < 0 ? -depSans : depSans;
        long long aAvec = depAvec < 0 ? -depAvec : depAvec;
        if (aSans > sautSans) { sautSans = aSans; imageSans = i; }
        if (aAvec > sautAvec) { sautAvec = aAvec; imageAvec = i; }
    }
    std::printf("SANS_BORNE DISTANCE %lld SAUT %lld IMAGE ", distSans, sautSans);
    if (sautSans == 0) std::printf("AUCUNE\n"); else std::printf("%d\n", imageSans);
    std::printf("AVEC_BORNE DISTANCE %lld SAUT %lld IMAGE ", distAvec, sautAvec);
    if (sautAvec == 0) std::printf("AUCUNE\n"); else std::printf("%d\n", imageAvec);
    std::printf("REMPLACES %d\n", remplaces);
    return 0;
}
