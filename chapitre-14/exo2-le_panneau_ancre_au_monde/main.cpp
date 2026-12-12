
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    int L, C;
    cin >> L >> C;

    const double PI = acos(-1.0);
    double D = static_cast<double>(L) / C;

    long long px, pz, nx, nz, h;
    cin >> px >> pz >> nx >> nz >> h;

    int P;
    cin >> P;

    int k = 0;

    double distanceMax = 0.0;
    bool existe = false;

    for (int i = 1; i <= P; i++) {
        long long x, z;
        cin >> x >> z;

        // Vecteur du panneau vers le visiteur
        long long vx = x - px;
        long long vz = z - pz;

        // Vérification de la face du panneau
        long long produit = vx * nx + vz * nz;

        if (produit <= 0) {
            cout << i << " DOS\n";
        }
        else {
            // Carré de la distance
            long long d2 = vx * vx + vz * vz;

            if (d2 < 250000) {
                double d = sqrt(static_cast<double>(d2));

                cout << i << " " << llround(d)
                     << " TROP_PRES\n";
            }
            else {
                // Distance réelle
                double d = sqrt(static_cast<double>(d2));

                // Angle couvert par la lettre
                double aRad = 2.0 * atan(
                    static_cast<double>(h) / (2.0 * d)
                );

                double aDeg = aRad * 180.0 / PI;

                // Pixels couverts
                double p = aDeg * D;

                // Détermination du verdict
                string verdict;

                if (p < 12.0) {
                    verdict = "ILLISIBLE";
                }
                else if (p < 20.0) {
                    verdict = "PENIBLE";
                }
                else {
                    verdict = "LISIBLE";
                    k++;
                }

                // Mise à jour de la distance maximale
                if (!existe || d > distanceMax) {
                    distanceMax = d;
                }

                existe = true;

                // Affichage
                cout << i << " " << llround(d) << " "
                     << fixed << setprecision(1) << p
                     << " " << verdict << "\n";
            }
        }
    }

    // Bilan des positions lisibles
    cout << "LISIBLE " << k << " SUR " << P << "\n";

    // Calcul de la hauteur minimale
    if (existe) {
        double A = 20.0 / D;
        double ARad = A * PI / 180.0;

        double m = 2.0 * distanceMax * tan(ARad / 2.0);

        cout << "HAUTEUR_MIN "
             << static_cast<long long>(ceil(m)) << "\n";
    }
    else {
        cout << "HAUTEUR_MIN AUCUNE\n";
    }

    return 0;
}
