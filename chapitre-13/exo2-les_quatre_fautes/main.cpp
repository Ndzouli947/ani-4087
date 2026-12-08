
#include <iostream>
#include <cmath>
using namespace std;

int main() {

    //  Lecture de la vitesse et du nombre de poses
    int v, N;
    cin >> v >> N;

    //  Cas particulier : aucune pose
    if (N == 0) {
        cout << "AUCUNE POSE\n";
        return 0;
    }

    //  Initialisation des compteurs
    int plonge = 0;
    int monte = 0;
    int lent = 0;
    int roule = 0;
    int garde = 0;

    const double PI = 3.14159265358979323846;

    //  Traitement de chaque pose
    for (int i = 1; i <= N; i++) {

        int lacet, tangage, roulis;
        cin >> lacet >> tangage >> roulis;

        //  Conversion des angles en radians
        double yaw = lacet * PI / 180.0;
        double pitch = tangage * PI / 180.0;
        double roll = roulis * PI / 180.0;

        // Calcul de la direction avant
        double Fx = -cos(pitch) * sin(yaw);
        double Fy = sin(pitch);
        double Fz = -cos(pitch) * cos(yaw);

        //  Composante verticale de la droite
        double Ry = sin(roll) * cos(pitch);

        //  Calcul de la longueur horizontale
        double L = sqrt(Fx * Fx + Fz * Fz);

        //  Detection du garde-fou
        bool estGarde = (L <= 0.0001);

        //  Calcul des vitesses
        double vy = v * Fy;
        double h = v * L;
        double ly = v * Ry;

        //  Arrondissement des vitesses
        long long vyArrondi = llround(vy);
        long long hArrondi = llround(h);
        long long lyArrondi = llround(ly);

        //  Affichage des trois valeurs
        cout << i << " "
             << vyArrondi << " "
             << hArrondi << " "
             << lyArrondi;

        bool aucun = true;

        //  Detection de PLONGE
        if (vyArrondi < 0) {
            cout << " PLONGE";
            plonge++;
            aucun = false;
        }

        //  Detection de MONTE
        if (vyArrondi > 0) {
            cout << " MONTE";
            monte++;
            aucun = false;
        }

        //  Detection de LENT
        if (hArrondi < v) {
            cout << " LENT";
            lent++;
            aucun = false;
        }

        //  Detection de ROULE
        if (lyArrondi != 0) {
            cout << " ROULE";
            roule++;
            aucun = false;
        }

        //  Detection de GARDE
        if (estGarde) {
            cout << " GARDE";
            garde++;
            aucun = false;
        }

        //  Aucun symptome
        if (aucun) {
            cout << " AUCUNE";
        }

        cout << "\n";
    }

    //  Affichage du bilan final
    cout << "PLONGE " << plonge
         << " MONTE " << monte
         << " LENT " << lent
         << " ROULE " << roule
         << " GARDE " << garde << "\n";

    return 0;
}
