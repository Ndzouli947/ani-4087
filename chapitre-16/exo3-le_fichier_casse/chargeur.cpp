
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Element {
    int id;
};

int main() {
    string ligne;
    int charges = 0;
    int ignores = 0;
    int corriges = 0;
    int prochain = 1;
    int plusGrandId = 0;

    set<int> identifiants;

    if (!getline(cin, ligne)) {
        cout << "REFUS ENTETE\n";
        cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    istringstream entete(ligne);

    string mot, nom;
    int version, compteur;
    string supplement;

    if (!(entete >> mot >> nom >> version >> compteur) ||
        (entete >> supplement) ||
        mot != "lieu" || compteur <= 0) {
        cout << "REFUS ENTETE\n";
        cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    if (version != 1) {
        cout << "REFUS VERSION\n";
        cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    prochain = compteur;

    int numeroLigne = 1;

    while (getline(cin, ligne)) {
        numeroLigne++;

        istringstream flux(ligne);

        string type, forme;
        int id;
        double px, py, pz;
        double qx, qy, qz, qw;
        double sx, sy, sz;

        if (!(flux >> type >> id >> forme
              >> px >> py >> pz
              >> qx >> qy >> qz >> qw
              >> sx >> sy >> sz) ||
            type != "element" || id <= 0) {

            cout << numeroLigne << " IGNOREE TRONQUEE\n";
            ignores++;
            continue;
        }

        if (flux >> supplement) {
            cout << numeroLigne << " IGNOREE TRONQUEE\n";
            ignores++;
            continue;
        }

        if (forme != "cube" &&
            forme != "plan" &&
            forme != "sphere") {

            cout << numeroLigne << " IGNOREE FORME\n";
            ignores++;
            continue;
        }

        if (identifiants.count(id)) {
            cout << numeroLigne << " IGNOREE DOUBLON\n";
            ignores++;
            continue;
        }

        if (sx <= 0 || sy <= 0 || sz <= 0) {
            cout << numeroLigne << " IGNOREE TAILLE\n";
            ignores++;
            continue;
        }

        double norme = sqrt(
            qx * qx + qy * qy +
            qz * qz + qw * qw
        );

        if (norme < 0.000001) {
            cout << numeroLigne << " IGNOREE ORIENTATION\n";
            ignores++;
            continue;
        }

        identifiants.insert(id);
        charges++;

        plusGrandId = max(plusGrandId, id);

        if (abs(norme - 1.0) > 0.001) {
            qx /= norme;
            qy /= norme;
            qz /= norme;
            qw /= norme;

            cout << numeroLigne << " CORRIGEE "
                 << fixed << setprecision(4)
                 << qx << " " << qy << " "
                 << qz << " " << qw << '\n';

            corriges++;
        } else {
            cout << numeroLigne << " OK\n";
        }
    }

    prochain = max(prochain, plusGrandId + 1);

    cout << "CHARGES " << charges
         << " IGNORES " << ignores
         << " CORRIGES " << corriges << '\n';

    cout << "PROCHAIN " << prochain << '\n';

    return 0;
}
