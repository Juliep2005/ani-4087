
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <regex>
#include <cctype>

using namespace std;

// Vérifie si le numéro de série est valide.
bool serialValide(const string& s) {
    static const regex motif(
        R"(^[A-Za-z0-9._-]+(:[0-9]+)?$)"
    );

    if (!regex_match(s, motif)) {
        return false;
    }

    for (unsigned char c : s) {
        if (isalnum(c)) {
            return true;
        }
    }

    return false;
}

// Retire les séquences de couleurs ANSI.
string retirerCouleurs(const string& ligne) {
    string resultat;

    for (size_t i = 0; i < ligne.size();) {
        size_t debut = i;
        size_t j = i;

        // Séquence ANSI réelle : ESC [ ... m
        if (ligne[i] == '\x1b' &&
            i + 1 < ligne.size() &&
            ligne[i + 1] == '[') {

            j = i + 2;
        }
        // Séquence ANSI littérale : ^[[ ... m
        else if (ligne.compare(i, 3, "^[[") == 0) {
            j = i + 3;
        }
        else {
            resultat += ligne[i];
            ++i;
            continue;
        }

        while (j < ligne.size() &&
               ((ligne[j] >= '0' && ligne[j] <= '9') ||
                ligne[j] == ';')) {
            ++j;
        }

        if (j < ligne.size() && ligne[j] == 'm') {
            i = j + 1;
        }
        else {
            resultat.append(ligne, debut, 1);
            i = debut + 1;
        }
    }

    return resultat;
}

// Structure représentant un appareil.
struct Appareil {
    string serie;
    string etat;
    string abi;
};

int main() {
    string ligne;
    bool enteteTrouvee = false;

    vector<Appareil> appareils;

    // Lecture de toutes les lignes.
    while (getline(cin, ligne)) {
        string propre = retirerCouleurs(ligne);

        istringstream flux(propre);

        vector<string> champs;
        string champ;

        while (flux >> champ) {
            champs.push_back(champ);
        }

        // Recherche de l'en-tête SERIAL.
        if (!enteteTrouvee) {
            if (!champs.empty() && champs[0] == "SERIAL") {
                enteteTrouvee = true;
            }

            continue;
        }

        // Reconnaissance des appareils.
        if (champs.size() >= 4 &&
            serialValide(champs[0])) {

            appareils.push_back({
                champs[0],
                champs[1],
                champs.back()
            });
        }
    }

    int prets = 0;

    bool nonAutorise = false;
    bool horsLigne = false;
    bool architecturesDifferentes = false;

    string premiereSerie;
    string premiereAbi;

    // Analyse des appareils.
    for (const Appareil& appareil : appareils) {
        if (appareil.etat == "device") {
            ++prets;

            if (premiereSerie.empty()) {
                premiereSerie = appareil.serie;
                premiereAbi = appareil.abi;
            }
            else if (appareil.abi != premiereAbi) {
                architecturesDifferentes = true;
            }
        }

        if (appareil.etat == "unauthorized") {
            nonAutorise = true;
        }

        if (appareil.etat == "offline") {
            horsLigne = true;
        }
    }

    // Affichage de la liste des appareils.
    for (size_t i = 0; i < appareils.size(); ++i) {
        cout << i + 1 << ' '
             << appareils[i].serie << ' '
             << appareils[i].etat << '\n';
    }

    // Affichage du bilan.
    cout << "APPAREILS " << appareils.size()
         << " PRETS " << prets << '\n';

    // Détermination du verdict.
    if (prets == 0) {
        if (nonAutorise) {
            cout << "NON_AUTORISE\n";
        }
        else if (horsLigne) {
            cout << "HORS_LIGNE\n";
        }
        else {
            cout << "AUCUN\n";
        }
    }
    else if (architecturesDifferentes) {
        cout << "ABI_MELANGEES\n";
    }
    else {
        cout << "CIBLE " << premiereSerie
             << ' ' << premiereAbi << '\n';
    }

    return 0;
}
