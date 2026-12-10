#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int P = 0, C = 0;
    if (!(std::cin >> P >> C) || P == 0) {
        std::printf("AUCUNE PERSONNE\n");
        return 0;
    }
    std::vector<std::string> noms(C);
    for (int j = 0; j < C; j++) std::cin >> noms[j];

    std::vector<std::string> personnes(P);
    std::vector<std::vector<int> > notes(P, std::vector<int>(C, 0)); // note par configuration
    std::vector<std::vector<int> > passage(P, std::vector<int>(C, 0)); // note par rang d'essai
    std::vector<std::vector<int> > classement(P);

    for (int p = 0; p < P; p++) {
        std::cin >> personnes[p];
        for (int r = 0; r < C; r++) {
            std::string conf;
            int note;
            std::cin >> conf >> note;
            for (int j = 0; j < C; j++) {
                if (noms[j] == conf) notes[p][j] = note;
            }
            passage[p][r] = note;
        }
        std::vector<int> ordre(C);
        for (int j = 0; j < C; j++) ordre[j] = j;
        const std::vector<int>& nt = notes[p];
        std::stable_sort(ordre.begin(), ordre.end(),
                         [&nt](int a, int b) { return nt[a] > nt[b]; });
        classement[p] = ordre;

        std::string ligne = personnes[p];
        for (int j : ordre) ligne += " " + noms[j];
        std::printf("%s\n", ligne.c_str());
    }

    bool identiques = true;
    for (int p = 1; p < P; p++) {
        if (classement[p] != classement[0]) identiques = false;
    }
    std::printf("IDENTIQUES %s\n", identiques ? "OUI" : "NON");

    for (int j = 0; j < C; j++) {
        long long somme = 0;
        for (int p = 0; p < P; p++) somme += notes[p][j];
        std::printf("MOYENNE %s %lld\n", noms[j].c_str(), somme * 10 / P);
    }
    for (int r = 0; r < C; r++) {
        long long somme = 0;
        for (int p = 0; p < P; p++) somme += passage[p][r];
        std::printf("PASSAGE %d %lld\n", r + 1, somme * 10 / P);
    }

    for (int place = 0; place < 2; place++) {
        int commun = C > place ? classement[0][place] : -1;
        for (int p = 1; p < P && commun >= 0; p++) {
            if (classement[p][place] != commun) commun = -1;
        }
        const char* mot = place == 0 ? "PREMIER_PARTOUT" : "SECOND_PARTOUT";
        if (commun >= 0) std::printf("%s %s\n", mot, noms[commun].c_str());
        else std::printf("%s AUCUNE\n", mot);
    }
    return 0;
}
