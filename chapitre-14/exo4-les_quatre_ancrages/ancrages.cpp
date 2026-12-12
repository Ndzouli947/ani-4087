
#include <iostream>
#include <cstdlib>
using namespace std;

// Ramener un lacet entre 0 et 3.
int moduloPositif(int k) {
    return ((k % 4) + 4) % 4;
}

// Tourner un decalage local selon le lacet.
void rotation(long long a, long long b, int k,
              long long &x, long long &z) {
    k = moduloPositif(k);

    if (k == 0) {
        x = a;
        z = b;
    } else if (k == 1) {
        x = b;
        z = -a;
    } else if (k == 2) {
        x = -a;
        z = -b;
    } else {
        x = -b;
        z = a;
    }
}

// Verifier si le panneau est dans le champ de vision.
bool estVu(long long hx, long long hz,
           long long px, long long pz, int hk) {

    int k = moduloPositif(hk);

    // Vecteurs avant et droite de la tete.
    long long avantX[] = {0, -1, 0, 1};
    long long avantZ[] = {-1, 0, 1, 0};

    long long droiteX[] = {1, 0, -1, 0};
    long long droiteZ[] = {0, -1, 0, 1};

    // Vecteur allant de la tete au panneau.
    long long vx = px - hx;
    long long vz = pz - hz;

    // Projections sur l'avant et la droite.
    long long F = vx * avantX[k] + vz * avantZ[k];
    long long G = vx * droiteX[k] + vz * droiteZ[k];

    return F > 0 && llabs(G) <= F;
}

int main() {
    long long mx, mz;
    long long bx, bz;
    long long tx, tz;
    long long ax, az;

    cin >> mx >> mz >> bx >> bz
        >> tx >> tz >> ax >> az;

    int N;
    cin >> N;

    int compteurMonde = 0;
    int compteurCorps = 0;
    int compteurMain = 0;
    int compteurTete = 0;

    for (int t = 1; t <= N; t++) {
        long long hx, hz, px, pz;
        int hk, pk;

        cin >> hx >> hz >> hk >> px >> pz >> pk;

        // 1. Ancrage MONDE : position fixe.
        long long mondeX = mx;
        long long mondeZ = mz;

        // 2. Ancrage CORPS : suit la position de la tete.
        long long corpsX = hx + bx;
        long long corpsZ = hz + bz;

        // 3. Ancrage MAIN : tourne avec le lacet de la main.
        long long mainDX, mainDZ;
        rotation(ax, az, pk, mainDX, mainDZ);

        long long mainX = px + mainDX;
        long long mainZ = pz + mainDZ;

        // 4. Ancrage TETE : tourne avec le lacet de la tete.
        long long teteDX, teteDZ;
        rotation(tx, tz, hk, teteDX, teteDZ);

        long long teteX = hx + teteDX;
        long long teteZ = hz + teteDZ;

        // Determiner la visibilite des quatre panneaux.
        bool vuMonde = estVu(hx, hz, mondeX, mondeZ, hk);
        bool vuCorps = estVu(hx, hz, corpsX, corpsZ, hk);
        bool vuMain = estVu(hx, hz, mainX, mainZ, hk);
        bool vuTete = estVu(hx, hz, teteX, teteZ, hk);

        // Afficher les resultats dans l'ordre demande.
        cout << t << " MONDE " << mondeX << " "
             << mondeZ << " " << (vuMonde ? "VU" : "HORS") << "\n";

        cout << t << " CORPS " << corpsX << " "
             << corpsZ << " " << (vuCorps ? "VU" : "HORS") << "\n";

        cout << t << " MAIN " << mainX << " "
             << mainZ << " " << (vuMain ? "VU" : "HORS") << "\n";

        cout << t << " TETE " << teteX << " "
             << teteZ << " " << (vuTete ? "VU" : "HORS") << "\n";

        // Comptabiliser les panneaux visibles.
        if (vuMonde) compteurMonde++;
        if (vuCorps) compteurCorps++;
        if (vuMain) compteurMain++;
        if (vuTete) compteurTete++;
    }

    // Bilan final.
    cout << "VU MONDE " << compteurMonde
         << " CORPS " << compteurCorps
         << " MAIN " << compteurMain
         << " TETE " << compteurTete << "\n";

    return 0;
}
