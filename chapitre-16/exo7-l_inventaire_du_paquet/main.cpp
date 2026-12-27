
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Fichier {
    string chemin;
    long long octets;
    string type;
    string configuration;
    long long livree;
    long long employee;
};

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers(n);

    long long total = 0;
    long long gain = 0;

    for (int i = 0; i < n; ++i) {
        Fichier& fichier = fichiers[i];

        cin >> fichier.chemin >> fichier.octets >> fichier.type;

        fichier.configuration = "";
        fichier.livree = 0;
        fichier.employee = 0;

        if (fichier.type == "TEXTURE") {
            cin >> fichier.livree >> fichier.employee;
        } else if (fichier.type == "EXECUTABLE") {
            cin >> fichier.configuration;
        }

        total += fichier.octets;
    }

    bool aucun = true;

    for (const Fichier& fichier : fichiers) {
        if (fichier.octets <= 102400) {
            continue;
        }

        aucun = false;
        string verdict;

        if (fichier.type == "TEXTURE") {
            if (fichier.livree > fichier.employee) {
                long long rapport = fichier.livree / fichier.employee;
                long long reduction = rapport * rapport;

                verdict = "REDUIRE " + to_string(reduction);

                gain += fichier.octets - fichier.octets / reduction;
            } else {
                verdict = "NECESSAIRE";
            }
        } else if (fichier.type == "EXECUTABLE") {
            if (fichier.configuration == "Debug") {
                verdict = "REFAIRE_EN_RELEASE";
            } else {
                verdict = "NECESSAIRE";
            }
        } else {
            verdict = "A_JUSTIFIER";
        }

        cout << fichier.chemin << " "
             << fichier.octets << " "
             << verdict << '\n';
    }

    if (aucun) {
        cout << "AUCUN\n";
    }

    cout << "TOTAL " << total << '\n';
    cout << "GAIN " << gain << '\n';
    cout << "APRES " << total - gain << '\n';

    return 0;
}
