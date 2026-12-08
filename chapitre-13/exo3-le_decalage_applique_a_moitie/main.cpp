#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;

    //  Calcul du decalage total
    long long ox = 0, oz = 0;

    for (int i = 0; i < N; i++) {
        long long dx, dz;
        cin >> dx >> dz;

        ox += dx;
        oz += dz;
    }

    //  Lecture de la position de la tete
    long long tx, ty, tz;
    cin >> tx >> ty >> tz;

    //  Lecture du nombre d'objets
    int M;
    cin >> M;

    cout << "DECALAGE " << ox << " " << oz << "\n";

    if (M == 0) {
        cout << "AUCUN OBJET\n";
        return 0;
    }

    //  Position de la camera apres le decalage
    long long cx = tx + ox;
    long long cy = ty;
    long long cz = tz + oz;

    // Stockage des noms des objets decroches
    string decroches = "";

    //  Traitement de chaque objet
    for (int i = 0; i < M; i++) {
        string nom;
        char type;
        long long x, y, z;

        cin >> nom >> type >> x >> y >> z;

        long long justeX, justeY, justeZ;
        long long moitieX, moitieY, moitieZ;

        if (type == 'S') {

            // Version JUSTE : objet et camera decales
            justeX = (x + ox) - cx;
            justeY = y - cy;
            justeZ = (z + oz) - cz;

            // Version MOITIE : seule la camera est decalee
            moitieX = x - cx;
            moitieY = y - cy;
            moitieZ = z - cz;

        } else {

            // Objet D : le decor ne bouge jamais
            justeX = x - cx;
            justeY = y - cy;
            justeZ = z - cz;

            moitieX = justeX;
            moitieY = justeY;
            moitieZ = justeZ;
        }

        //  Affichage des positions vues
        cout << nom
             << " JUSTE " << justeX << " " << justeY << " " << justeZ
             << " MOITIE " << moitieX << " " << moitieY << " " << moitieZ
             << "\n";

        // Verification du decrochage
        if (justeX != moitieX ||
            justeY != moitieY ||
            justeZ != moitieZ) {

            if (!decroches.empty()) {
                decroches += " ";
            }

            decroches += nom;
        }
    }

    //  Affichage final des objets decroches
    if (decroches.empty()) {
        cout << "DECROCHES AUCUN\n";
    } else {
        cout << "DECROCHES " << decroches << "\n";
    }

    return 0;
}
