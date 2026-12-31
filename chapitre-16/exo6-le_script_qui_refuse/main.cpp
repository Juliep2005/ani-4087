#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <array>
#include <cctype>

using namespace std;

// Normalise un chemin :
// - remplace les antislashs par des slashs ;
// - convertit les caractères en minuscules ;
// - supprime les slashs finaux.
string norm(string s) {
    for (char& c : s) {
        if (c == '\\') {
            c = '/';
        }

        c = (char) tolower((unsigned char) c);
    }

    while (s.size() > 1 && s.back() == '/') {
        s.pop_back();
    }

    return s;
}

int main() {
    int S;

    if (!(cin >> S)) {
        return 0;
    }

    if (S == 0) {
        cout << "AUCUN\n";
        return 0;
    }

    // Traitement de chaque scénario.
    for (int sc = 1; sc <= S; sc++) {
        string cfg, repo, key, log;
        int D;

        cin >> cfg >> repo >> key >> log >> D;

        // Lecture des appareils.
        vector<array<string, 3>> dev(D);

        for (auto& d : dev) {
            cin >> d[0] >> d[1] >> d[2];
        }

        // Lecture du mode d'exécution.
        string mode;
        cin >> mode;

        int codes[4] = {};

        if (mode == "POUR_DE_VRAI") {
            for (int& i : codes) {
                cin >> i;
            }
        }

        // Fonction d'affichage des résultats.
        auto out = [&](string s) {
            cout << sc << ' ' << s << '\n';
        };

        // Vérification de la configuration.
        if (cfg != "Release") {
            out("ARRET CONFIGURATION");
            continue;
        }

        out("OK CONFIGURATION");

        // Vérification de la présence de la clé.
        if (key == "AUCUNE") {
            out("ARRET CLE_ABSENTE");
            continue;
        }

        // Vérification de l'emplacement de la clé.
        string r = norm(repo);
        string k = norm(key);

        if (k.size() > r.size() &&
            k.compare(0, r.size(), r) == 0 &&
            k[r.size()] == '/') {

            out("ARRET CLE_DANS_LE_DEPOT");
            continue;
        }

        out("OK CLE");

        // Vérification du journal.
        out(log == "OUI" ? "OK JOURNAL" : "REMARQUE JOURNAL");

        // Analyse de l'état des appareils.
        int ready = 0;

        bool una = false;
        bool off = false;

        string abi;
        bool mixed = false;

        for (auto& d : dev) {
            if (d[1] == "device") {
                ready++;

                if (abi.empty()) {
                    abi = d[2];
                }
                else if (abi != d[2]) {
                    mixed = true;
                }
            }

            if (d[1] == "unauthorized") {
                una = true;
            }

            if (d[1] == "offline") {
                off = true;
            }
        }

        // Vérification de la disponibilité des appareils.
        if (!ready) {
            out(
                una ? "ARRET NON_AUTORISE" :
                off ? "ARRET HORS_LIGNE" :
                      "ARRET AUCUN_APPAREIL"
            );

            continue;
        }

        out("OK APPAREILS " + to_string(ready));

        // Vérification de la compatibilité des ABI.
        if (mixed) {
            out("ARRET ABI_MELANGEES");
            continue;
        }

        out("OK ABI " + abi);
        out("TOUT_PASSE");

        // Mode de vérification sans exécution réelle.
        if (mode == "VERIFIER") {
            out("RIEN_FAIT");
            continue;
        }

        // Étapes du processus de livraison.
        const char* steps[] = {
            "CONSTRUIRE",
            "EMPAQUETER",
            "SIGNER",
            "INSTALLER"
        };

        bool failed = false;

        for (int j = 0; j < 4; j++) {
            if (codes[j]) {
                out(string("ECHEC ") + steps[j]);
                failed = true;
                break;
            }

            out(string("FAIT ") + steps[j]);
        }

        // Résultat final.
        if (!failed) {
            out("LIVRE");
        }
    }

    return 0;
}
