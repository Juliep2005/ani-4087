#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Segment {
    long long debut;
    long long fin;
    std::string genre;
    std::string risque;
};

static std::string risqueDe(const std::string& genre) {
    if (genre == "TETE" || genre == "MARCHE") return "NUL";
    if (genre == "CONSTANTE") return "FAIBLE";
    if (genre == "ACCELERE" || genre == "VERTICAL") return "FORT";
    if (genre == "ROTATION" || genre == "SUBI") return "TRES_FORT";
    return "NUL";
}

int main() {
    long long T = 0;
    int n = 0;
    std::cin >> T;
    if (!(std::cin >> n)) n = 0;

    std::vector<Segment> segments;
    bool signe = false;
    long long tSigne = 0;
    std::string genreSigne;

    for (int i = 0; i < n; i++) {
        long long t;
        std::string type, genre;
        std::cin >> t >> type >> genre;
        if (type == "MOUVEMENT") {
            if (!segments.empty()) segments.back().fin = t;
            segments.push_back({t, T, genre, risqueDe(genre)});
        } else if (type == "SIGNE" && !signe) {
            signe = true;
            tSigne = t;
            genreSigne = genre;
        }
    }

    if (segments.empty()) {
        std::printf("SEGMENT AUCUN\n");
    } else {
        for (const Segment& s : segments) {
            std::printf("SEGMENT %lld %lld %s %s\n", s.debut, s.fin, s.genre.c_str(), s.risque.c_str());
        }
    }
    if (signe) std::printf("PREMIER_SIGNE %lld %s\n", tSigne, genreSigne.c_str());
    else std::printf("PREMIER_SIGNE AUCUN\n");

    long long arret = signe ? tSigne : T;
    std::printf("ARRET %lld\n", arret);

    long long conflit = 0;
    for (const Segment& s : segments) {
        if (s.risque == "FORT" || s.risque == "TRES_FORT") {
            long long fin = std::min(s.fin, arret);
            if (fin > s.debut) conflit += fin - s.debut;
        }
    }
    std::printf("CONFLIT %lld\n", conflit);
    std::printf("DE_TROP %lld\n", T - arret);
    return 0;
}
