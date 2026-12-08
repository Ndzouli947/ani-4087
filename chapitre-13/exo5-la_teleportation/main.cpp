#include <iostream>
using namespace std;

int main() {
    // Lecture de la taille de la salle
    long long L;
    cin >> L;

    // Position initiale de l'utilisateur
    long long px, pz;
    cin >> px >> pz;

    // Nombre d'images
    int N;
    cin >> N;

    // Initialisation
    int sauts = 0;
    bool gachettePrecedente = false;
    bool pointValide = false;

    long long pointX = 0;
    long long pointZ = 0;

    // Traitement des images
    for (int i = 1; i <= N; i++) {

        int g;
        long long ox, oy, oz;
        long long dx, dy, dz;

        cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        // CAS 1 : la gachette est tenue
        if (g == 1) {

            gachettePrecedente = true;

            // Le rayon doit descendre
            if (dy >= 0) {
                pointValide = false;
                cout << i << " VISE HORS\n";
            } else {

                // Calcul du point d'intersection avec le sol
                pointX = ox + (dx * oy) / (-dy);
                pointZ = oz + (dz * oy) / (-dy);

                // Verification des limites de la salle
                if (pointX >= -L && pointX <= L &&
                    pointZ >= -L && pointZ <= L) {

                    pointValide = true;

                    cout << i << " VISE "
                         << pointX << " " << pointZ << "\n";

                } else {

                    pointValide = false;

                    cout << i << " VISE HORS\n";
                }
            }
        }

        // CAS 2 : la gachette est relachee
        else {

            // On detecte un relachement uniquement
            // si la gachette etait tenue avant
            if (gachettePrecedente) {

                if (pointValide) {

                    // Teleportation
                    px = pointX;
                    pz = pointZ;

                    sauts++;

                    cout << i << " SAUT "
                         << px << " " << pz << "\n";

                } else {

                    cout << i << " ANNULE\n";
                }
            }

            // La gachette est maintenant relachee
            gachettePrecedente = false;
            pointValide = false;
        }
    }

    //  Affichage de la position finale
    cout << "POSITION " << px << " " << pz << "\n";

    // Nombre total de teleportations
    cout << "SAUTS " << sauts << "\n";

    return 0;
}
