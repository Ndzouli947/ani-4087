
#include <iostream>
using namespace std;

int main() {
    // Dimensions et position du panneau.
    double cx, cy, zp, W, H;
    cin >> cx >> cy >> zp >> W >> H;

    // Dimensions de l'image en pixels.
    int PX, PY;
    cin >> PX >> PY;

    // Nombre de rayons.
    int R;
    cin >> R;

    int touches = 0;

    // Traiter chaque rayon.
    for (int i = 1; i <= R; i++) {
        double ox, oy, oz;
        double dx, dy, dz;

        cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // Premier refus : la main est derriere le panneau.
        if (oz <= zp) {
            cout << i << " DOS\n";
        }

        // Deuxieme refus : le rayon est parallele au panneau.
        else if (dz == 0) {
            cout << i << " PARALLELE\n";
        }

        // Troisieme refus : le rayon s'eloigne du panneau.
        else if (dz > 0) {
            cout << i << " OPPOSE\n";
        }

        // Le rayon se dirige vers le panneau.
        else {
            // Calcul du parametre d'intersection.
            double t = (zp - oz) / dz;

            // Coordonnees du point d'intersection.
            double x = ox + t * dx;
            double y = oy + t * dy;

            // Coordonnees normalisees sur le panneau.
            double u = (x - (cx - W / 2.0)) / W;
            double v = ((cy + H / 2.0) - y) / H;

            // Verifier si le point est sur le panneau.
            if (u < 0 || u >= 1 || v < 0 || v >= 1) {
                cout << i << " HORS\n";
            } else {
                // Convertir les coordonnees en pixels.
                int col = static_cast<int>(u * PX);
                int lig = static_cast<int>(v * PY);

                cout << i << " PIXEL " << col << " "
                     << lig << "\n";

                touches++;
            }
        }
    }

    // Afficher le bilan final.
    cout << "TOUCHES " << touches << " SUR " << R << "\n";

    return 0;
}
