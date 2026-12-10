#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Configuration {
    string nom;
    int note;
    int ordre;
};

int main() {
    int P, C;
    cin >> P >> C;

    if (P == 0) {
        cout << "AUCUNE PERSONNE" << endl;
        return 0;
    }

    vector<string> noms(C);

    for (int i = 0; i < C; i++) {
        cin >> noms[i];
    }

    vector<vector<string>> rangs(P);
    vector<int> sommes(C, 0);
    vector<int> sommesRangs(C, 0);

    for (int i = 0; i < P; i++) {
        string personne;
        cin >> personne;

        vector<Configuration> configs(C);

        for (int j = 0; j < C; j++) {
            string nom;
            int note;
            cin >> nom >> note;

            int ordre = 0;

            for (int k = 0; k < C; k++) {
                if (noms[k] == nom) {
                    ordre = k;
                    sommes[k] += note;
                    break;
                }
            }

            // Moyenne selon l'ordre réel des essais
            sommesRangs[j] += note;

            configs[j] = {nom, note, ordre};
        }

        // Trier par note décroissante
        // En cas d'égalité, respecter l'ordre initial
        sort(configs.begin(), configs.end(),
            [](const Configuration& a, const Configuration& b) {
                if (a.note != b.note)
                    return a.note > b.note;

                return a.ordre < b.ordre;
            });

        cout << personne;

        for (const auto& config : configs) {
            cout << " " << config.nom;
            rangs[i].push_back(config.nom);
        }

        cout << endl;
    }

    // Vérifier les classements
    bool identiques = true;

    for (int i = 1; i < P; i++) {
        if (rangs[i] != rangs[0]) {
            identiques = false;
            break;
        }
    }

    cout << "IDENTIQUES "
         << (identiques ? "OUI" : "NON") << endl;

    // Moyennes des configurations
    for (int i = 0; i < C; i++) {
        cout << "MOYENNE " << noms[i] << " "
             << sommes[i] * 10 / P << endl;
    }

    // Moyennes des rangs de passage
    for (int i = 0; i < C; i++) {
        cout << "PASSAGE " << i + 1 << " "
             << sommesRangs[i] * 10 / P << endl;
    }

    // Première partout
    bool premierPartout = true;
    string premier = rangs[0][0];

    for (int i = 1; i < P; i++) {
        if (rangs[i][0] != premier) {
            premierPartout = false;
            break;
        }
    }

    cout << "PREMIER_PARTOUT "
         << (premierPartout ? premier : "AUCUNE") << endl;

    // Deuxième partout
    bool secondPartout = (C >= 2);
    string second = "AUCUNE";

    if (secondPartout) {
        second = rangs[0][1];

        for (int i = 1; i < P; i++) {
            if (rangs[i][1] != second) {
                secondPartout = false;
                break;
            }
        }
    }

    cout << "SECOND_PARTOUT "
         << (secondPartout ? second : "AUCUNE") << endl;

    return 0;
}
