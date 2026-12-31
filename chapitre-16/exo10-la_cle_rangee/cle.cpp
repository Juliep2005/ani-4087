#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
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

// Extrait le dossier parent d'un chemin.
string folder(string s) {
    size_t p = s.find_last_of('/');

    return p == string::npos ? "" : s.substr(0, p);
}

int main() {
    string machine, depot;
    int k;

    if (!(cin >> machine >> depot >> k)) {
        return 0;
    }

    depot = norm(depot);

    vector<pair<string, string>> copies;
    set<pair<string, string>> places;

    bool allHere = true;

    // Lecture et vérification des copies de la clé.
    for (int i = 1; i <= k; i++) {
        string m, p;

        cin >> m >> p;

        p = norm(p);

        copies.push_back({m, p});
        places.insert({m, folder(p)});

        bool here = (m == machine);
        allHere &= here;

        // Vérifie si la copie se trouve dans le dépôt.
        bool in = here &&
                  p.size() > depot.size() &&
                  p.compare(0, depot.size(), depot) == 0 &&
                  p[depot.size()] == '/';

        cout << i << ' '
             << (here ? "ICI" : "AILLEURS") << ' '
             << (in ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT")
             << '\n';
    }

    // Lecture de l'emplacement du mot de passe.
    string pm, pp;

    cin >> pm >> pp;

    pp = norm(pp);

    // Affichage du nombre d'emplacements distincts.
    cout << "ENDROITS " << places.size() << '\n';

    bool issue = false;

    // Vérification du nombre d'emplacements.
    if (places.size() < 3) {
        cout << "MANQUE_ENDROITS\n";
        issue = true;
    }

    // Vérification de l'existence d'une copie externe.
    if (allHere) {
        cout << "AUCUNE_COPIE_AILLEURS\n";
        issue = true;
    }

    // Vérification de l'emplacement du mot de passe.
    if (places.count({pm, folder(pp)})) {
        cout << "MOT_DE_PASSE_A_COTE\n";
        issue = true;
    }

    // Résultat final de la vérification.
    cout << (issue ? "FICHE_A_REPRENDRE" : "FICHE_VALIDE")
         << '\n';

    return 0;
}
