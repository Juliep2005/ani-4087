#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <algorithm>

using namespace std;

// Arrondit une coordonnée au multiple le plus proche de p.
long long snap(long long x, long long p) {
    long long a = llabs(x);
    long long q = a / p;
    long long r = a % p;

    if (2 * r >= p) {
        q++;
    }

    return (x < 0 ? -1 : 1) * q * p;
}

int main() {
    long long p;
    int n;

    if (!(cin >> p >> n)) {
        return 0;
    }

    // Structure représentant les coordonnées d'un mur.
    struct W {
        long long x1, z1;
        long long x2, z2;
    };

    vector<W> w;

    // Lecture et traitement des murs.
    for (int i = 0; i < n; i++) {
        string m;
        W a;

        cin >> m
            >> a.x1 >> a.z1
            >> a.x2 >> a.z2;

        // Application de l'aimantation si nécessaire.
        if (m == "AIMANTE") {
            a.x1 = snap(a.x1, p);
            a.z1 = snap(a.z1, p);
            a.x2 = snap(a.x2, p);
            a.z2 = snap(a.z2, p);
        }

        w.push_back(a);

        // Affichage des coordonnées du mur.
        cout << i + 1 << ' '
             << a.x1 << ' '
             << a.z1 << ' '
             << a.x2 << ' '
             << a.z2 << '\n';
    }

    // Calcul des jonctions et des fentes.
    int joints = 0;
    long long maxgap = 0;

    for (int i = 0; i < n; i++) {
        auto& a = w[i];
        auto& b = w[(i + 1) % n];

        long long dx = b.x1 - a.x2;
        long long dz = b.z1 - a.z2;

        // Vérification de la jonction entre deux murs.
        if (dx == 0 && dz == 0) {
            joints++;
        }

        // Calcul de la distance entre les extrémités.
        long long gap = (long long) sqrt(
            (long double) dx * dx +
            (long double) dz * dz
        );

        // Ajustement pour obtenir la partie entière exacte.
        while ((gap + 1) * (gap + 1) <= dx * dx + dz * dz) {
            gap++;
        }

        while (gap * gap > dx * dx + dz * dz) {
            gap--;
        }

        maxgap = max(maxgap, gap);
    }

    // Affichage du bilan final.
    cout << "JOINTS " << joints
         << " SUR " << n
         << "\nFENTE_MAX " << maxgap
         << '\n';

    return 0;
}
