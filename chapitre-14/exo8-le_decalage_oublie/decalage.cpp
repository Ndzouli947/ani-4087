
#include <iostream>
#include <cmath>
using namespace std;

// Ramener le lacet entre 0 et 3.
int moduloPositif(int k) {
    return ((k % 4) + 4) % 4;
}

// Calculer la distance et le cote d'un auditeur.
void calculer(long long sx, long long sz,
              long long x, long long z,
              int k, long long &dist,
              const char *&cote) {

    // Vecteur allant de l'auditeur vers la source.
    long long vx = sx - x;
    long long vz = sz - z;

    // Distance euclidienne arrondie vers le bas.
    long double carre =
        (long double)vx * vx + (long double)vz * vz;

    dist = static_cast<long long>(sqrtl(carre));

    // Normaliser le lacet.
    k = moduloPositif(k);

    // Vecteur droite selon le lacet.
    long long droiteX[] = {1, 0, -1, 0};
    long long droiteZ[] = {0, -1, 0, 1};

    // Produit scalaire.
    long long R = vx * droiteX[k] + vz * droiteZ[k];

    // Determiner le cote.
    if (R > 0) {
        cote = "DROITE";
    } else if (R < 0) {
        cote = "GAUCHE";
    } else {
        cote = "AXE";
    }
}

int main() {
    // Position de la source.
    long long sx, sz;
    cin >> sx >> sz;

    // Nombre d'images.
    int N;
    cin >> N;

    // Decalage cumule du monde.
    long long decalageX = 0;
    long long decalageZ = 0;

    // Plus grand ecart entre les deux distances.
    long long ecartMax = 0;

    for (int t = 1; t <= N; t++) {
        long long hx, hz;
        long long mx, mz;
        int k;

        cin >> hx >> hz >> k >> mx >> mz;

        // Mettre a jour le decalage avant tout calcul.
        decalageX += mx;
        decalageZ += mz;

        // Position de l'auditeur AVEC le decalage.
        long long avecX = hx + decalageX;
        long long avecZ = hz + decalageZ;

        // Position de l'auditeur SANS le decalage.
        long long sansX = hx;
        long long sansZ = hz;

        // Calcul pour l'auditeur AVEC.
        long long distAvec;
        const char *coteAvec;

        calculer(sx, sz, avecX, avecZ,
                 k, distAvec, coteAvec);

        // Calcul pour l'auditeur SANS.
        long long distSans;
        const char *coteSans;

        calculer(sx, sz, sansX, sansZ,
                 k, distSans, coteSans);

        // Calculer l'ecart absolu des distances.
        long long ecart = distAvec - distSans;

        if (ecart < 0) {
            ecart = -ecart;
        }

        if (ecart > ecartMax) {
            ecartMax = ecart;
        }

        // Afficher les resultats de l'image.
        cout << t
             << " AVEC " << distAvec << " " << coteAvec
             << " SANS " << distSans << " " << coteSans
             << "\n";
    }

    // Afficher le plus grand ecart.
    cout << "ECART_MAX " << ecartMax << "\n";

    return 0;
}
