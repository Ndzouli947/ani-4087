#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

struct Appareil {
    string serie;
    string etat;
    string abi;
};

string normaliserChemin(string chemin) {
    for (char& caractere : chemin) {
        if (caractere == '\\') {
            caractere = '/';
        }

        caractere = static_cast<char>(
            tolower(static_cast<unsigned char>(caractere))
        );
    }

    while (chemin.size() > 1 && chemin.back() == '/') {
        chemin.pop_back();
    }

    return chemin;
}

void afficher(int scenario, const string& message) {
    cout << scenario << " " << message << '\n';
}

void traiterScenario(int numero) {
    string configuration;
    string depot;
    string cle;
    string journal;

    cin >> configuration >> depot >> cle >> journal;

    int nombreAppareils;
    cin >> nombreAppareils;

    vector<Appareil> appareils(nombreAppareils);

    for (int i = 0; i < nombreAppareils; ++i) {
        cin >> appareils[i].serie
            >> appareils[i].etat
            >> appareils[i].abi;
    }

    string mode;
    cin >> mode;

    int codes[4] = {0, 0, 0, 0};

    if (mode == "POUR_DE_VRAI") {
        for (int i = 0; i < 4; ++i) {
            cin >> codes[i];
        }
    }

    // 1. Vérification de la configuration
    if (configuration != "Release") {
        afficher(numero, "ARRET CONFIGURATION");
        return;
    }

    afficher(numero, "OK CONFIGURATION");

    // 2. Vérification de la clé
    if (cle == "AUCUNE") {
        afficher(numero, "ARRET CLE_ABSENTE");
        return;
    }

    string depotNormalise = normaliserChemin(depot);
    string cleNormalisee = normaliserChemin(cle);

    string prefixe = depotNormalise;

    if (prefixe.back() != '/') {
        prefixe += '/';
    }

    if (cleNormalisee.compare(0, prefixe.size(), prefixe) == 0) {
        afficher(numero, "ARRET CLE_DANS_LE_DEPOT");
        return;
    }

    afficher(numero, "OK CLE");

    // 3. Vérification du journal
    if (journal == "OUI") {
        afficher(numero, "OK JOURNAL");
    } else {
        afficher(numero, "REMARQUE JOURNAL");
    }

    // 4. Vérification des appareils
    int nombrePrets = 0;
    bool unauthorized = false;
    bool offline = false;

    string abiCommune;
    bool abiMelangees = false;

    for (const Appareil& appareil : appareils) {
        if (appareil.etat == "device") {
            ++nombrePrets;

            if (abiCommune.empty()) {
                abiCommune = appareil.abi;
            } else if (appareil.abi != abiCommune) {
                abiMelangees = true;
            }
        } else if (appareil.etat == "unauthorized") {
            unauthorized = true;
        } else if (appareil.etat == "offline") {
            offline = true;
        }
    }

    if (nombrePrets == 0) {
        if (unauthorized) {
            afficher(numero, "ARRET NON_AUTORISE");
        } else if (offline) {
            afficher(numero, "ARRET HORS_LIGNE");
        } else {
            afficher(numero, "ARRET AUCUN_APPAREIL");
        }

        return;
    }

    afficher(numero, "OK APPAREILS " + to_string(nombrePrets));

    if (abiMelangees) {
        afficher(numero, "ARRET ABI_MELANGEES");
        return;
    }

    afficher(numero, "OK ABI " + abiCommune);

    // 5. Toutes les vérifications sont passées
    afficher(numero, "TOUT_PASSE");

    if (mode == "VERIFIER") {
        afficher(numero, "RIEN_FAIT");
        return;
    }

    // 6. Exécution des étapes de livraison
    const string etapes[4] = {
        "CONSTRUIRE",
        "EMPAQUETER",
        "SIGNER",
        "INSTALLER"
    };

    for (int i = 0; i < 4; ++i) {
        if (codes[i] == 0) {
            afficher(numero, "FAIT " + etapes[i]);
        } else {
            afficher(numero, "ECHEC " + etapes[i]);
            return;
        }
    }

    afficher(numero, "LIVRE");
}

int main() {
    int nombreScenarios;
    cin >> nombreScenarios;

    if (nombreScenarios == 0) {
        cout << "AUCUN\n";
        return 0;
    }

    for (int i = 1; i <= nombreScenarios; ++i) {
        traiterScenario(i);
    }

    return 0;
}
