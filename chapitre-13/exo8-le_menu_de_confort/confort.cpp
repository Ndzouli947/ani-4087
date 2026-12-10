#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool estEntier(const string& s) {
    if (s.empty()) return false;

    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

int main() {
    int N;
    cin >> N;

    string deplacement = "teleportation";
    string rotation = "crans";
    string angle = "30";
    string vignettage = "modere";
    string vitesse = "2500";

    bool choixD = false, choixR = false;
    bool choixA = false, choixV = false, choixVit = false;

    vector<string> refuses, inconnues;

    for (int i = 0; i < N; i++) {
        string cle, valeur;
        cin >> cle >> valeur;

        if (cle == "deplacement") {
            if (valeur == "teleportation" || valeur == "continu") {
                deplacement = valeur;
                choixD = true;
            } else refuses.push_back(cle);
        }
        else if (cle == "rotation") {
            if (valeur == "crans" || valeur == "continue") {
                rotation = valeur;
                choixR = true;
            } else refuses.push_back(cle);
        }
        else if (cle == "angle") {
            if (estEntier(valeur)) {
                try {
                    int n = stoi(valeur);
                    if (n >= 15 && n <= 90) {
                        angle = valeur;
                        choixA = true;
                    } else refuses.push_back(cle);
                } catch (...) {
                    refuses.push_back(cle);
                }
            } else refuses.push_back(cle);
        }
        else if (cle == "vignettage") {
            if (valeur == "aucun" || valeur == "leger" ||
                valeur == "modere" || valeur == "fort") {
                vignettage = valeur;
                choixV = true;
            } else refuses.push_back(cle);
        }
        else if (cle == "vitesse") {
            if (estEntier(valeur)) {
                try {
                    int n = stoi(valeur);
                    if (n >= 1000 && n <= 3000) {
                        vitesse = valeur;
                        choixVit = true;
                    } else refuses.push_back(cle);
                } catch (...) {
                    refuses.push_back(cle);
                }
            } else refuses.push_back(cle);
        }
        else {
            inconnues.push_back(cle);
        }
    }

    cout << "deplacement " << deplacement << " "
         << (choixD ? "CHOISI" : "DEFAUT") << "\n";

    cout << "rotation " << rotation << " "
         << (choixR ? "CHOISI" : "DEFAUT") << "\n";

    cout << "angle " << angle << " "
         << (choixA ? "CHOISI" : "DEFAUT") << "\n";

    cout << "vignettage " << vignettage << " "
         << (choixV ? "CHOISI" : "DEFAUT") << "\n";

    cout << "vitesse " << vitesse << " "
         << (choixVit ? "CHOISI" : "DEFAUT") << "\n";

    cout << "acceleration aucune FIXE\n";
    cout << "vertical jamais FIXE\n";

    cout << "REFUSES";
    if (refuses.empty()) cout << " AUCUN";
    else {
        for (string cle : refuses) cout << " " << cle;
    }
    cout << "\n";

    cout << "INCONNUES";
    if (inconnues.empty()) cout << " AUCUNE";
    else {
        for (string cle : inconnues) cout << " " << cle;
    }
    cout << "\n";

    return 0;
}
