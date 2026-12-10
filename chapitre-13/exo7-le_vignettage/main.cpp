
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    long long vmax, F, Pf, Po, hz;
    int N;

    cin >> vmax >> F >> Pf >> Po >> hz >> N;

    long long c = 0;
    long long maximum = 0;
    int assombries = 0;

    for (int i = 1; i <= N; i++) {
        long long v;
        cin >> v;

        // Limiter la vitesse a vmax
        v = min(v, vmax);

        // Calculer la fermeture souhaitee
        long long cible = (F * v) / vmax;

        // Initialiser la variation de fermeture
        if (cible > c) {
            c = min(c + Pf, cible);
        }
        else if (cible < c) {
            c = max(c - Po, cible);
        }

        // Mettre a jour les statistiques
        maximum = max(maximum, c);

        if (c > 0) {
            assombries++;
        }

        // Afficher le resultat de l'image
        cout << i << " " << cible << " " << c << "\n";
    }

    // Nombre d'images pour fermer completement
    long long nf = (F + Pf - 1) / Pf;

    // Nombre d'images pour ouvrir completement
    long long no = (F + Po - 1) / Po;

    // Calcul des durees en millisecondes
    long long tf = (nf * 1000) / hz;
    long long to = (no * 1000) / hz;

    // Affichage des statistiques
    cout << "FERMETURE " << nf << " IMAGES "
         << tf << " MS\n";

    cout << "OUVERTURE " << no << " IMAGES "
         << to << " MS\n";

    cout << "MAX " << maximum
         << " IMAGES_ASSOMBRIES " << assombries << "\n";

    return 0;
}
