#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Mur {
    int id;
    int x1;
    int z1;
    int x2;
    int z2;
};

int main() {
    int n;
    cin >> n;

    if (n == 0) {
        cout << "AUCUN\n";
        return 0;
    }

    vector<Mur> lieu;
    vector<Mur> faites;
    vector<Mur> defaites;

    int prochainId = 1;
    int boutonPrecedent = 0;

    int premierX = 0;
    int premierZ = 0;
    int courantX = 0;
    int courantZ = 0;

    for (int i = 1; i <= n; i++) {
        string commande;
        cin >> commande;

        string phase;

        if (commande == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                Mur mur = faites.back();
                faites.pop_back();

                lieu.pop_back();
                defaites.push_back(mur);

                phase = "ANNULE";
            }
        }
        else if (commande == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                Mur mur = defaites.back();
                defaites.pop_back();

                faites.push_back(mur);
                lieu.push_back(mur);

                phase = "REFAIT";
            }
        }
        else {
            int bouton = stoi(commande);
            int x, z;
            cin >> x >> z;

            if (bouton == 1 && boutonPrecedent == 0) {
                premierX = x;
                premierZ = z;

                courantX = x;
                courantZ = z;

                phase = "DEBUT";
            }
            else if (bouton == 1 && boutonPrecedent == 1) {
                courantX = x;
                courantZ = z;

                phase = "APERCU";
            }
            else if (bouton == 0 && boutonPrecedent == 1) {
                long long dx = courantX - premierX;
                long long dz = courantZ - premierZ;

                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    Mur mur = {
                        prochainId++,
                        premierX,
                        premierZ,
                        courantX,
                        courantZ
                    };

                    lieu.push_back(mur);
                    faites.push_back(mur);

                    defaites.clear();

                    phase = "POSE";
                }
            }
            else {
                phase = "VISEE";
            }

            boutonPrecedent = bouton;
        }

        cout << i << " " << phase << " "
             << lieu.size() << " "
             << faites.size() << " "
             << defaites.size() << '\n';
    }

    if (lieu.empty()) {
        cout << "AUCUN\n";
    } else {
        for (const Mur& mur : lieu) {
            cout << "MUR " << mur.id << " "
                 << mur.x1 << " " << mur.z1 << " "
                 << mur.x2 << " " << mur.z2 << '\n';
        }
    }

    return 0;
}
