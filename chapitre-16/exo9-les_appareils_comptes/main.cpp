
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <regex>
#include <cctype>

using namespace std;

// Vérifie si le numéro de série est valide.
bool serial(const string& s) {
    static const regex re(R"(^[A-Za-z0-9._-]+(:[0-9]+)?$)");

    if (!regex_match(s, re)) {
        return false;
    }

    for (char c : s) {
        if (isalnum((unsigned char)c)) {
            return true;
        }
    }

    return false;
}

// Supprime les séquences ANSI de couleur.
string nettoyer(const string& line) {
    string result;

    for (size_t i = 0; i < line.size();) {
        size_t j = i;

        // Séquence ANSI réelle : ESC [ ... m
        if (line[i] == '\x1b' &&
            i + 1 < line.size() &&
            line[i + 1] == '[') {

            j = i + 2;

            while (j < line.size() &&
                   ((line[j] >= '0' && line[j] <= '9') ||
                    line[j] == ';')) {
                j++;
            }

            if (j < line.size() && line[j] == 'm') {
                i = j + 1;
                continue;
            }
        }

        // Séquence ANSI littérale : ^[[ ... m
        if (line.compare(i, 3, "^[ [") == 0 ||
            line.compare(i, 3, "^[ [") == 0) {

            j = i + 3;

            while (j < line.size() &&
                   ((line[j] >= '0' && line[j] <= '9') ||
                    line[j] == ';')) {
                j++;
            }

            if (j < line.size() && line[j] == 'm') {
                i = j + 1;
                continue;
            }
        }

        result += line[i];
        i++;
    }

    return result;
}

int main() {
    string line;
    bool header = false;

    struct D {
        string s;
        string state;
        string abi;
    };

    vector<D> ds;

    // Lecture des lignes.
    while (getline(cin, line)) {
        string cleaned = nettoyer(line);

        istringstream ss(cleaned);

        vector<string> w;
        string x;

        while (ss >> x) {
            w.push_back(x);
        }

        // Recherche de l'en-tête.
        if (!header) {
            if (!w.empty() && w[0] == "SERIAL") {
                header = true;
            }

            continue;
        }

        // Enregistrement des appareils.
        if (w.size() >= 4 && serial(w[0])) {
            ds.push_back({w[0], w[1], w.back()});
        }
    }

    int ready = 0;

    bool una = false;
    bool off = false;
    bool mix = false;

    string abi;
    string first;

    // Analyse des appareils.
    for (const auto& d : ds) {
        if (d.state == "device") {
            ready++;

            if (first.empty()) {
                first = d.s;
                abi = d.abi;
            }
            else if (abi != d.abi) {
                mix = true;
            }
        }

        if (d.state == "unauthorized") {
            una = true;
        }

        if (d.state == "offline") {
            off = true;
        }
    }

    // Affichage des appareils.
    for (int i = 0; i < (int)ds.size(); i++) {
        cout << i + 1 << ' '
             << ds[i].s << ' '
             << ds[i].state << '\n';
    }

    // Affichage du bilan.
    cout << "APPAREILS " << ds.size()
         << " PRETS " << ready << '\n';

    // Détermination du résultat.
    if (!ready) {
        if (una) {
            cout << "NON_AUTORISE\n";
        }
        else if (off) {
            cout << "HORS_LIGNE\n";
        }
        else {
            cout << "AUCUN\n";
        }
    }
    else if (mix) {
        cout << "ABI_MELANGEES\n";
    }
    else {
        cout << "CIBLE " << first
             << ' ' << abi << '\n';
    }

    return 0;
}
