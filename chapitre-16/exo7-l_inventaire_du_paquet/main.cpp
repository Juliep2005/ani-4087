
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n;

    if (!(cin >> n)) {
        return 0;
    }

    if (n == 0) {
        cout << "AUCUN\n";
        cout << "TOTAL 0\n";
        cout << "GAIN 0\n";
        cout << "APRES 0\n";
        return 0;
    }

    const long long seuil = 102400;

    long long total = 0;
    long long gain = 0;

    vector<string> resultats;

    for (int i = 0; i < n; i++) {
        string chemin;
        string type;
        long long octets;

        cin >> chemin >> octets >> type;

        total += octets;

        string verdict;

        if (type == "TEXTURE") {
            long long livree;
            long long employee;

            cin >> livree >> employee;

            if (livree > employee) {
                long long rapport = livree / employee;
                long long reduction = rapport * rapport;

                verdict = "REDUIRE " + to_string(reduction);

                if (octets > seuil) {
                    gain += octets - octets / reduction;
                }
            }
            else {
                verdict = "NECESSAIRE";
            }
        }
        else if (type == "EXECUTABLE") {
            string config;
            cin >> config;

            if (config == "Debug") {
                verdict = "REFAIRE_EN_RELEASE";
            }
            else {
                verdict = "NECESSAIRE";
            }
        }
        else {
            verdict = "A_JUSTIFIER";
        }

        if (octets > seuil) {
            resultats.push_back(
                chemin + " " + to_string(octets) + " " + verdict
            );
        }
    }

    if (resultats.empty()) {
        cout << "AUCUN\n";
    }
    else {
        for (const string& resultat : resultats) {
            cout << resultat << '\n';
        }
    }

    cout << "TOTAL " << total << '\n';
    cout << "GAIN " << gain << '\n';
    cout << "APRES " << total - gain << '\n';

    return 0;
}
