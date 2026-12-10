
#include <iostream>
#include <cstdlib>
using namespace std;

int main() {
    int S, C, N;

    cin >> S >> C;
    cin >> N;

    if (N == 0) {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;

    int cumul = 0;
    int crans = 0;
    int sansArmement = 0;

    for (int i = 1; i <= N; i++) {
        int a;
        cin >> a;

        int pivot = 0;
        int valeur = abs(a);

        // Compter les crans sans armement
        if (valeur > S) {
            sansArmement++;
        }

        // Déclenchement d'un cran
        if (!arme && valeur > S) {

            if (a > 0) {
                pivot = C;
            } else {
                pivot = -C;
            }

            arme = true;
            crans++;
        }

        // Désarmement sous la moitié du seuil
        else if (arme && 2 * valeur < S) {
            arme = false;
        }

        // Mise à jour du cumul
        cumul += pivot;

        // Ramener le cumul entre 0 et 359
        int lacet = ((cumul % 360) + 360) % 360;

        cout << i << " " << pivot << " " << lacet << "\n";
    }

    cout << "CRANS " << crans
         << " SANS_ARMEMENT " << sansArmement << "\n";

    return 0;
}
