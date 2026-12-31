
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

// Formate une valeur avec le nombre de chiffres significatifs demandé.
string fmt(int k, float v) {
    char b[128];

    snprintf(b, sizeof(b), "%.*g", k, (double)v);

    return b;
}

int main() {
    int n;

    if (!(cin >> n)) {
        return 0;
    }

    int lost6 = 0;
    int diff6 = 0;
    int lost9 = 0;
    int diff9 = 0;

    string line;
    getline(cin, line);

    for (int i = 1; i <= n; i++) {
        getline(cin, line);

        float v = strtof(line.c_str(), nullptr);

        string t6 = fmt(6, v);
        string t9 = fmt(9, v);

        float r6 = strtof(t6.c_str(), nullptr);
        float r9 = strtof(t9.c_str(), nullptr);

        string f6 = fmt(6, r6);
        string f9 = fmt(9, r9);

        bool g6 = (r6 == v);
        bool g9 = (r9 == v);

        bool m6 = (f6 == t6);
        bool m9 = (f9 == t9);

        lost6 += !g6;
        diff6 += !m6;

        lost9 += !g9;
        diff9 += !m9;

        cout << i << ' '
             << t6 << ' '
             << (g6 ? "GARDE" : "PERDU") << ' '
             << (m6 ? "MEME" : "DIFFERENT") << ' '
             << t9 << ' '
             << (g9 ? "GARDE" : "PERDU") << ' '
             << (m9 ? "MEME" : "DIFFERENT")
             << '\n';
    }

    cout << "SIX PERDUS " << lost6
         << " DIFFERENTS " << diff6
         << "\nNEUF PERDUS " << lost9
         << " DIFFERENTS " << diff9
         << '\n';

    return 0;
}
