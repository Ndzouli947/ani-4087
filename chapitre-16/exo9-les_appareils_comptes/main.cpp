
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>

using namespace std;

string retirerCouleurs(const string& ligne) {
    string resultat;
    size_t i = 0;

    while (i < ligne.size()) {
        size_t debutCode = string::npos;
        size_t j = i;

        // Séquence ANSI réelle : ESC[
        if (ligne[i] == '\x1B' &&
            i + 1 < ligne.size() &&
            ligne[i + 1] == '[') {
            debutCode = i;
            j = i + 2;
        }
        // Séquence littérale : ^[[
        else if (ligne[i] == '^' &&
                 i + 2 < ligne.size() &&
                 ligne[i + 1] == '[' &&
                 ligne[i + 2] == '[') {
            debutCode = i;
            j = i + 3;
        }

        if (debutCode != string::npos) {
            while (j < ligne.size() &&
                   (isdigit(static_cast<unsigned char>(ligne[j])) ||
                    ligne[j] == ';')) {
                j++;
            }

            if (j < ligne.size() && ligne[j] == 'm') {
                i = j + 1;
                continue;
            }
        }

        resultat += ligne[i];
        i++;
    }

    return resultat;
}

bool estSerieValide(const string& serie) {
    if (serie.empty()) {
        return false;
    }

    size_t fin = serie.find(':');
    string adresse = serie.substr(0, fin);

    if (adresse.empty()) {
        return false;
    }

    bool contientAlphanumerique = false;

    for (char c : adresse) {
        if (isalnum(static_cast<unsigned char>(c))) {
            contientAlphanumerique = true;
        } else if (c != '.' && c != '_' && c != '-') {
            return false;
        }
    }

    if (!contientAlphanumerique) {
        return false;
    }

    if (fin != string::npos) {
        string port = serie.substr(fin + 1);

        if (port.empty()) {
            return false;
        }

        for (char c : port) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
    }

    return true;
}

int main() {
    string ligne;
    bool enteteTrouve = false;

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

        if (!enteteTrouve) {
            if (!champs.empty() && champs[0] == "SERIAL") {
                enteteTrouve = true;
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

        cout << nombreAppareils << " "
             << serie << " "
             << etat << "\n";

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
