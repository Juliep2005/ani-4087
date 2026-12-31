#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

int main() {
    long long F, sd, sr, td, tr;
    int n;

    if (!(cin >> F >> sd >> sr >> td >> tr >> n)) {
        return 0;
    }

    long long sumd = 0;
    long long sumr = 0;

    int falseAlerts = 0;
    int trueProblems = 0;

    // Lecture et analyse des mesures.
    for (int i = 1; i <= n; i++) {
        long long d, r;
        cin >> d >> r;

        sumd += d;
        sumr += r;

        // Vérification des seuils.
        bool od = d * F <= 10000;
        bool orr = r * F <= 10000;

        string a = od ? "OK" : "TROP";
        string b = orr ? "OK" : "TROP";
        string v;

        // Détermination du résultat.
        if (od && orr) {
            v = "RIEN";
        }
        else if (!od && orr) {
            v = "FAUSSE_ALERTE";
            falseAlerts++;
        }
        else if (!od && !orr) {
            v = "VRAI_PROBLEME";
        }
        else {
            v = "A_VERIFIER";
        }

        if (!orr) {
            trueProblems++;
        }

        // Affichage du résultat de la mesure.
        cout << i << ' '
             << a << ' '
             << b << ' '
             << v << '\n';
    }

    // Calcul et affichage des ratios.
    cout << fixed << setprecision(2);

    cout << "TAILLE "
         << (sr ? double(sd) / sr : 0)
         << "\nDEMARRAGE "
         << (tr ? double(td) / tr : 0)
         << '\n';

    if (n) {
        cout << "IMAGE "
             << (sumr ? double(sumd) / sumr : 0)
             << '\n';
    }

    // Bilan des alertes et des problèmes.
    cout << "FAUSSES_ALERTES " << falseAlerts
         << " VRAIS_PROBLEMES " << trueProblems
         << '\n';

    return 0;
}
