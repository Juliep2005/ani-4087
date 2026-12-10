#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

// vrai si la chaîne ne contient que des chiffres
static bool toutChiffres(const std::string& s) {
    if (s.empty() || s.size() > 9) return false;
    for (char ch : s) {
        if (ch < '0' || ch > '9') return false;
    }
    return true;
}

static bool dans(const std::string& v, const std::vector<std::string>& permises) {
    for (const std::string& p : permises) {
        if (p == v) return true;
    }
    return false;
}

int main() {
    const char* cles[5] = {"deplacement", "rotation", "angle", "vignettage", "vitesse"};
    std::string valeur[5] = {"teleportation", "crans", "30", "modere", "2500"};
    bool choisi[5] = {false, false, false, false, false};

    int n = 0;
    if (!(std::cin >> n)) n = 0;
    std::vector<std::string> refuses, inconnues;

    for (int i = 0; i < n; i++) {
        std::string cle, val;
        std::cin >> cle >> val;
        int k = -1;
        for (int j = 0; j < 5; j++) {
            if (cle == cles[j]) k = j;
        }
        if (k < 0) {
            inconnues.push_back(cle);
            continue;
        }
        bool ok = false;
        if (k == 0) ok = dans(val, {"teleportation", "continu"});
        else if (k == 1) ok = dans(val, {"crans", "continue"});
        else if (k == 3) ok = dans(val, {"aucun", "leger", "modere", "fort"});
        else if (toutChiffres(val)) {
            long long x = std::stoll(val);
            if (k == 2) ok = (x >= 15 && x <= 90);
            else ok = (x >= 1000 && x <= 3000);
        }
        if (ok) {
            valeur[k] = val;
            choisi[k] = true;
        } else {
            refuses.push_back(cle);
        }
    }

    for (int j = 0; j < 5; j++) {
        std::printf("%s %s %s\n", cles[j], valeur[j].c_str(), choisi[j] ? "CHOISI" : "DEFAUT");
    }
    std::printf("acceleration aucune FIXE\n");
    std::printf("vertical jamais FIXE\n");

    std::string ligne = "REFUSES";
    if (refuses.empty()) ligne += " AUCUN";
    for (const std::string& r : refuses) ligne += " " + r;
    std::printf("%s\n", ligne.c_str());

    ligne = "INCONNUES";
    if (inconnues.empty()) ligne += " AUCUNE";
    for (const std::string& u : inconnues) ligne += " " + u;
    std::printf("%s\n", ligne.c_str());
    return 0;
}
