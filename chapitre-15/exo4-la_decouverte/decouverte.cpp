#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Hote {
    std::string ip;
    std::string code;
    long long derniere;
};

int main() {
    long long T;
    int n = 0;
    std::cin >> T;
    if (!(std::cin >> n)) {
        n = 0;
    }

    std::vector<Hote> hotes;
    int arrivees = 0, partis = 0;
    for (int i = 0; i < n; i++) {
        long long t;
        std::string type;
        std::cin >> t >> type;
        std::string ip, code;
        if (type == "BALISE") {
            std::cin >> ip >> code;
        }

        // on retire d'abord les hôtes silencieux, dans l'ordre de la liste
        std::vector<Hote> restants;
        for (const Hote& h : hotes) {
            if (t - h.derniere > T) {
                std::printf("%lld PARTI %s %s\n", t, h.ip.c_str(), h.code.c_str());
                partis++;
            } else {
                restants.push_back(h);
            }
        }
        hotes = restants;

        if (type == "BALISE") {
            bool connu = false;
            for (Hote& h : hotes) {
                if (h.ip == ip && h.code == code) {
                    h.derniere = t;
                    connu = true;
                }
            }
            if (!connu) {
                hotes.push_back({ip, code, t});
                arrivees++;
            }
        } else {
            if (hotes.empty()) {
                std::printf("%lld VIDE\n", t);
            } else {
                for (const Hote& h : hotes) {
                    std::printf("%lld HOTE %s %s %lld\n", t, h.ip.c_str(), h.code.c_str(),
                                t - h.derniere);
                }
            }
        }
    }
    std::printf("ARRIVEES %d PARTIS %d\n", arrivees, partis);
    return 0;
}
