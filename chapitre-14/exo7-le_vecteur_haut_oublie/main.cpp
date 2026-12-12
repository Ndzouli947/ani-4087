
#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;

    int incomplets = 0;

    for (int i = 1; i <= N; i++) {
        // Vecteur avant.
        long long fx, fy, fz;

        // Vecteur haut.
        long long ux, uy, uz;

        // Direction vers la source.
        long long sx, sy, sz;

        cin >> fx >> fy >> fz
            >> ux >> uy >> uz
            >> sx >> sy >> sz;

        // Calcul du produit vectoriel r = f x u.
        long long rx = fy * uz - fz * uy;
        long long ry = fz * ux - fx * uz;
        long long rz = fx * uy - fy * ux;

        // Verifier si le vecteur droite est nul.
        bool droiteNulle = (rx == 0 && ry == 0 && rz == 0);

        // Verifier si le vecteur haut est nul.
        bool hautNul = (ux == 0 && uy == 0 && uz == 0);

        // Determiner le cote.
        string cote;

        if (droiteNulle) {
            cote = "SANS_DROITE";
        } else {
            long long R = sx * rx + sy * ry + sz * rz;

            if (R > 0) {
                cote = "DROITE";
            } else if (R < 0) {
                cote = "GAUCHE";
            } else {
                cote = "MILIEU";
            }
        }

        // Determiner la position par rapport au haut.
        string haut;

        if (hautNul) {
            haut = "INCONNU";
        } else {
            long long U = sx * ux + sy * uy + sz * uz;

            if (U > 0) {
                haut = "DESSUS";
            } else if (U < 0) {
                haut = "DESSOUS";
            } else {
                haut = "NIVEAU";
            }
        }

        // Determiner la position par rapport a l'avant.
        string avant;

        long long F = sx * fx + sy * fy + sz * fz;

        if (F > 0) {
            avant = "DEVANT";
        } else if (F < 0) {
            avant = "DERRIERE";
        } else {
            avant = "TRAVERS";
        }

        // Un auditeur est incomplet si r ou u est nul.
        if (droiteNulle || hautNul) {
            incomplets++;
        }

        // Afficher le resultat de cet auditeur.
        cout << i << " " << cote << " "
             << haut << " " << avant << "\n";
    }

    // Afficher le bilan final.
    cout << "INCOMPLETS " << incomplets
         << " SUR " << N << "\n";

    return 0;
}
