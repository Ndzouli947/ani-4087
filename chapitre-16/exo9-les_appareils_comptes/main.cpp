#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <regex>
#include <algorithm>
using namespace std;

bool estSerieValide(const string& serie) {
    static const regex format(
        R"(^[A-Za-z0-9._-]+(:[0-9]+)?$)"
    );

    if (!regex_match(serie, format)) {
        return false;
    }

    return any_of(serie.begin(), serie.end(),
        [](unsigned char c) {
            return isalnum(c);
        });
}

string retirerCouleurs(const string& ligne) {
    static const regex couleur(R"(\x1B\[[0-9;]*m)");
    return regex_replace(ligne, couleur, "");
}

int main() {
    string ligne;
    bool enTeteTrouve = false;

    int nombreAppareils = 0;
    int nombrePrets = 0;

    bool unauthorized = false;
    bool offline = false;
    bool abiMelangees = false;

    string premiereSerie;
    string premiereAbi;

    while (getline(cin, ligne)) {
        ligne = retirerCouleurs(ligne);

        stringstream ss(ligne);
        vector<string> champs;

        string mot;
        while (ss >> mot) {
            champs.push_back(mot);
        }

        if (!enTeteTrouve) {
            if (!champs.empty() && champs[0] == "SERIAL") {
                enTeteTrouve = true;
            }
            continue;
        }

        if (champs.size() < 4) {
            continue;
        }

        string serie = champs[0];
        string etat = champs[1];
        string abi = champs.back();

        if (!estSerieValide(serie)) {
            continue;
        }

        nombreAppareils++;

        if (etat == "device") {
            nombrePrets++;

            if (premiereSerie.empty()) {
                premiereSerie = serie;
                premiereAbi = abi;
            } else if (abi != premiereAbi) {
                abiMelangees = true;
            }
        }

        if (etat == "unauthorized") {
            unauthorized = true;
        }

        if (etat == "offline") {
            offline = true;
        }

        cout << nombreAppareils << " "
             << serie << " "
             << etat << "\n";
    }

    cout << "APPAREILS " << nombreAppareils
         << " PRETS " << nombrePrets << "\n";

    if (nombrePrets == 0) {
        if (unauthorized) {
            cout << "NON_AUTORISE\n";
        } else if (offline) {
            cout << "HORS_LIGNE\n";
        } else {
            cout << "AUCUN\n";
        }
    } else if (abiMelangees) {
        cout << "ABI_MELANGEES\n";
    } else {
        cout << "CIBLE " << premiereSerie
             << " " << premiereAbi << "\n";
    }

    return 0;
}
