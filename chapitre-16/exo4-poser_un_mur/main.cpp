#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Structure représentant un mur.
struct Wall {
    int id;
    int x1, z1;
    int x2, z2;
};

int main() {
    int n;

    if (!(cin >> n)) {
        return 0;
    }

    vector<Wall> done, undone;

    int next = 1;
    int prev = 0;

    int sx = 0, sz = 0;
    int lx = 0, lz = 0;

    if (n == 0) {
        cout << "AUCUN\n";
        return 0;
    }

    for (int i = 1; i <= n; i++) {
        string first;
        cin >> first;

        string phase;

        // Annulation de la dernière action.
        if (first == "ANNULER") {
            if (done.empty()) {
                phase = "REFUSE";
            }
            else {
                undone.push_back(done.back());
                done.pop_back();

                phase = "ANNULE";
            }
        }

        // Rétablissement de la dernière action annulée.
        else if (first == "REFAIRE") {
            if (undone.empty()) {
                phase = "REFUSE";
            }
            else {
                done.push_back(undone.back());
                undone.pop_back();

                phase = "REFAIT";
            }
        }

        // Traitement des actions de visée et de placement.
        else {
            int b = stoi(first);
            int x, z;

            cin >> x >> z;

            if (b == 1 && prev == 0) {
                sx = lx = x;
                sz = lz = z;

                phase = "DEBUT";
            }
            else if (b == 1 && prev == 1) {
                lx = x;
                lz = z;

                phase = "APERCU";
            }
            else if (b == 0 && prev == 1) {
                long long dx = lx - sx;
                long long dz = lz - sz;

                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                }
                else {
                    done.push_back({
                        next++,
                        sx,
                        sz,
                        lx,
                        lz
                    });

                    undone.clear();

                    phase = "POSE";
                }
            }
            else {
                phase = "VISEE";
            }

            prev = b;
        }

        // Affichage de l'état après chaque action.
        cout << i << ' '
             << phase << ' '
             << done.size() << ' '
             << done.size() << ' '
             << undone.size()
             << '\n';
    }

    // Affichage des murs restants.
    if (done.empty()) {
        cout << "AUCUN\n";
    }
    else {
        for (auto& w : done) {
            cout << "MUR "
                 << w.id << ' '
                 << w.x1 << ' '
                 << w.z1 << ' '
                 << w.x2 << ' '
                 << w.z2
                 << '\n';
        }
    }

    return 0;
}
