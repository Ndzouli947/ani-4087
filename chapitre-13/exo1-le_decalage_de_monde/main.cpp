
#include <iostream>
#include <cmath>
using namespace std;

int main() {

    // 1. Lecture de la vitesse et de la zone morte
    int v, dz;
    cin >> v >> dz;

    // 2. Lecture du nombre d'images
    int N;
    cin >> N;

    // Si aucune image
    if (N == 0) {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    // 3. Initialisation du decalage et de la distance
    double x = 0.0;
    double z = 0.0;
    double distance = 0.0;

    const double PI = 3.14159265358979323846;

    // 4. Traitement de chaque image
    for (int i = 1; i <= N; i++) {

        int lacet, tangage, sx, sy, dt;
        cin >> lacet >> tangage >> sx >> sy >> dt;

        string etat;

        // 5. Verification de la zone morte
        long long somme = 1LL * sx * sx + 1LL * sy * sy;
        long long seuil = 1LL * dz * dz;

        if (somme < seuil) {

            etat = "ZONE_MORTE";

        } else {

            // 6. Conversion des angles en radians
            double yaw = lacet * PI / 180.0;
            double pitch = tangage * PI / 180.0;

            // 7. Calcul de la direction avant du regard
            double fx = -sin(yaw) * cos(pitch);
            double fz = -cos(yaw) * cos(pitch);

            // 8. Calcul de la longueur du vecteur
            double L = sqrt(fx * fx + fz * fz);

            if (L <= 0.0001) {

                etat = "VERTICAL";

            } else {

                // 9. Normalisation du vecteur avant
                fx /= L;
                fz /= L;

                // 10. Calcul de la direction droite
                double rx = -fz;
                double rz = fx;

                // 11. Calcul de la part utile du joystick
                double a = sqrt(static_cast<double>(somme)) / 1000.0;
                double m = dz / 1000.0;

                double u = (a - m) / (1.0 - m);

                // 12. Longueur du pas
                double d = v * u * dt / 1000.0;

                // 13. Direction normalisee du joystick
                double nx = sx / (1000.0 * a);
                double ny = sy / (1000.0 * a);

                // 14. Calcul du deplacement
                double px = (fx * ny + rx * nx) * d;
                double pz = (fz * ny + rz * nx) * d;

                // 15. Mise a jour du decalage
                x += px;
                z += pz;

                // 16. Accumulation de la distance
                distance += sqrt(px * px + pz * pz);

                etat = "MARCHE";
            }
        }

        // 17. Affichage du resultat de l'image
        cout << i << " "
             << llround(x) << " "
             << llround(z) << " "
             << etat << "\n";
    }

    // 18. Affichage de la distance totale
    cout << "DISTANCE " << llround(distance) << "\n";

    return 0;
}
