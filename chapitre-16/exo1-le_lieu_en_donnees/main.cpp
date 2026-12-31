#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    unordered_map<string, int> stableId, reuseId;
    map<int, string> stable;

    vector<int> keptS, keptR;
    vector<string> keptNames;

    int next = 1;
    int errors = 0;

    for (int i = 0; i < n; i++) {
        string op;
        cin >> op;

        if (op == "AJOUT") {
            string name;
            cin >> name;

            int a = next++;
            stableId[name] = a;
            stable[a] = name;

            int b = 1;

            while (true) {
                bool used = false;

                for (auto &p : reuseId) {
                    if (p.second == b) {
                        used = true;
                        break;
                    }
                }

                if (!used) {
                    break;
                }

                ++b;
            }

            reuseId[name] = b;
        }

        else if (op == "SUPPR") {
            string name;
            cin >> name;

            auto a = stableId.find(name);

            if (a != stableId.end()) {
                stable.erase(a->second);
                stableId.erase(a);
            }

            reuseId.erase(name);
        }

        else if (op == "GARDE") {
            string name;
            cin >> name;

            keptS.push_back(stableId[name]);
            keptR.push_back(reuseId[name]);
            keptNames.push_back(name);
        }

        else if (op == "RETROUVE") {
            int g;
            cin >> g;

            string s = "ABSENT";
            string r = "ABSENT";
            string wanted = "";

            if (g >= 1 && g <= (int)keptS.size()) {
                int x = keptS[g - 1];
                int y = keptR[g - 1];

                for (auto &p : stable) {
                    if (p.first == x) {
                        s = p.second;
                    }
                }

                for (auto &p : reuseId) {
                    if (p.second == y) {
                        r = p.first;
                    }
                }

                wanted = keptNames[g - 1];

                if (r != "ABSENT" && r != wanted) {
                    ++errors;
                }
            }

            cout << g
                 << " STABLE " << s
                 << " REUTILISE " << r << '\n';
        }
    }

    if (stable.empty()) {
        cout << "AUCUN\n";
    }
    else {
        for (auto &p : stable) {
            cout << p.first << ' ' << p.second << '\n';
        }
    }

    cout << "PROCHAIN " << next
         << "\nERREURS " << errors << '\n';

    return 0;
}
