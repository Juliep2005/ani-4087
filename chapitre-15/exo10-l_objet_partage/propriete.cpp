#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long arrivee;
    long long id;
    std::string action;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    std::vector<Message> messages;
    for (int i = 0; i < n; i++) {
        long long t, id, lat;
        std::string action;
        std::cin >> t >> id >> action >> lat;
        messages.push_back({t + lat, id, action});
    }
    // tri stable : à arrivée égale, on garde l'ordre de l'entrée
    std::stable_sort(messages.begin(), messages.end(), [](const Message& a, const Message& b) {
        return a.arrivee < b.arrivee;
    });

    long long proprietaire = 0; // 0 : l'objet est libre, il appartient à l'hôte
    int accordes = 0, refuses = 0, ignores = 0;
    for (const Message& m : messages) {
        const char* resultat;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                accordes++;
                resultat = "ACCORDE";
            } else {
                refuses++;
                resultat = "REFUSE";
            }
        } else {
            if (proprietaire != 0 && m.id == proprietaire) {
                proprietaire = 0;
                resultat = "RENDU";
            } else {
                ignores++;
                resultat = "IGNORE";
            }
        }
        std::printf("%lld %lld %s %s\n", m.arrivee, m.id, m.action.c_str(), resultat);
    }
    std::printf("ACCORDES %d REFUSES %d IGNORES %d\n", accordes, refuses, ignores);
    std::printf("PROPRIETAIRE %lld\n", proprietaire);
    return 0;
}
