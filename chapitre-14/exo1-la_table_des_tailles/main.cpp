
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    int L, C;
    cin >> L >> C;

    double D = static_cast<double>(L) / C;

    int N;
    cin >> N;

    int k = 0;

    const double PI = acos(-1.0);

    for (int i = 0; i < N; i++) {
        int h, d;
        cin >> h >> d;

        // Calcul de l'angle en radians
        double aRad = 2.0 * atan(
            static_cast<double>(h) / (2.0 * d)
        );

        // Conversion en degrés
        double aDeg = aRad * 180.0 / PI;

        // Nombre de pixels couverts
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

        // Hauteur minimale lisible
        double A = 20.0 / D;
        double ARad = A * PI / 180.0;

        double m = 2.0 * d * tan(ARad / 2.0);

        int hauteurMin = static_cast<int>(ceil(m));

        // Affichage
        cout << fixed << setprecision(1);
        cout << h << " " << d << " " << p << " "
             << verdict << " " << hauteurMin << "\n";
    }

    cout << "LISIBLES " << k << " SUR " << N << "\n";

    return 0;
}
