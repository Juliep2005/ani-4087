#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <set>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

// Vérifie si une chaîne représente un nombre valide.
bool number(const string& s, double& v) {
    char* e = nullptr;

    v = strtod(s.c_str(), &e);

    return e && *e == '\0' && e != s.c_str() && isfinite(v);
}

int main() {
    string line;

    if (!getline(cin, line)) {
        return 0;
    }

    // Lecture et vérification de l'en-tête.
    istringstream h(line);

    string tag, name, version, extra;
    long long next;

    if (!(h >> tag >> name >> version >> next) ||
        h >> extra ||
        tag != "lieu" ||
        next <= 0) {

        cout << "REFUS ENTETE\n";
        cout << "LIEU_PRECEDENT_GARDE\n";

        return 0;
    }

    if (version != "1") {
        cout << "REFUS VERSION\n";
        cout << "LIEU_PRECEDENT_GARDE\n";

        return 0;
    }

    // Initialisation des compteurs et des identifiants.
    set<long long> ids;

    int loaded = 0;
    int ignored = 0;
    int corrected = 0;
    int k = 1;

    long long maxid = 0;

    // Lecture des éléments du fichier.
    while (getline(cin, line)) {
        ++k;

        istringstream ss(line);

        vector<string> w;
        string x;

        while (ss >> x) {
            w.push_back(x);
        }

        string reason;
        long long id = 0;

        double v[10]{};
        double norm = 0.0;

        // Vérification du nombre de champs et du type d'élément.
        if (w.size() != 13 || w[0] != "element") {
            reason = "TRONQUEE";
        }
        else {
            // Vérification de l'identifiant.
            try {
                size_t z;

                id = stoll(w[1], &z);

                if (z != w[1].size() || id <= 0) {
                    reason = "TRONQUEE";
                }
            }
            catch (...) {
                reason = "TRONQUEE";
            }

            // Lecture et validation des valeurs numériques.
            for (int j = 0; j < 10 && reason.empty(); j++) {
                if (!number(w[j + 3], v[j])) {
                    reason = "TRONQUEE";
                }
            }

            // Vérification de la forme.
            if (reason.empty() &&
                w[2] != "cube" &&
                w[2] != "plan" &&
                w[2] != "sphere") {

                reason = "FORME";
            }

            // Vérification des doublons.
            if (reason.empty() && ids.count(id)) {
                reason = "DOUBLON";
            }

            // Vérification des dimensions.
            if (reason.empty() &&
                (v[7] <= 0 || v[8] <= 0 || v[9] <= 0)) {

                reason = "TAILLE";
            }

            // Calcul de la norme du quaternion.
            norm = sqrt(
                v[3] * v[3] +
                v[4] * v[4] +
                v[5] * v[5] +
                v[6] * v[6]
            );

            // Vérification de l'orientation.
            if (reason.empty() && norm < 1e-6) {
                reason = "ORIENTATION";
            }
        }

        // Traitement des éléments invalides.
        if (!reason.empty()) {
            cout << k << " IGNOREE " << reason << '\n';

            ignored++;

            continue;
        }

        // Enregistrement de l'élément valide.
        ids.insert(id);

        loaded++;
        maxid = max(maxid, id);

        // Correction éventuelle du quaternion.
        if (fabs(norm - 1.0) > 0.001) {
            for (int j = 3; j <= 6; j++) {
                v[j] /= norm;
            }

            cout << k << " CORRIGEE "
                 << fixed << setprecision(4)
                 << v[3] << ' '
                 << v[4] << ' '
                 << v[5] << ' '
                 << v[6]
                 << defaultfloat << '\n';

            corrected++;
        }
        else {
            cout << k << " OK\n";
        }
    }

    // Affichage du bilan final.
    cout << "CHARGES " << loaded
         << " IGNORES " << ignored
         << " CORRIGES " << corrected
         << "\nPROCHAIN " << max(next, maxid + 1)
         << '\n';

    return 0;
}
