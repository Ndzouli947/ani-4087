
#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <set>
#include <utility>

using namespace std;

int main() {
    // Position de la tete en centimetres.
    double hx, hy, hz;
    cin >> hx >> hy >> hz;

    // Position de la source sonore en centimetres.
    double sx, sy, sz;
    cin >> sx >> sy >> sz;

    // Mode de fonctionnement.
    string mode;
    cin >> mode;

    // Nombre de lacets.
    int N;
    cin >> N;

    // Lire tous les lacets.
    vector<int> lacets(N);

    for (int i = 0; i < N; i++) {
        cin >> lacets[i];
    }

    // Ensemble des couples de gains arrondis.
    set<pair<long long, long long>> couples;

    // Vecteur de la tete vers la source, en metres.
    double vx = (sx - hx) / 100.0;
    double vy = (sy - hy) / 100.0;
    double vz = (sz - hz) / 100.0;

    // Distance entre la tete et la source.
    double dist = sqrt(vx * vx + vy * vy + vz * vz);

    // Calcul de l'attenuation avec un plancher de 1 metre.
    double att = 1.0;

    if (dist > 1.0) {
        att = 1.0 / dist;
    }

    // En mode FIGEE, conserver le premier lacet.
    int premierLacet = 0;

    if (N > 0) {
        premierLacet = lacets[0];
    }

    // Traiter chaque orientation de la tete.
    for (int i = 0; i < N; i++) {
        // Le lacet affiche est toujours celui qui a ete lu.
        int lacetAffiche = lacets[i];

        // Choisir le lacet utilise pour les calculs.
        int lacetCalcul = lacets[i];

        if (mode == "FIGEE") {
            lacetCalcul = premierLacet;
        }

        // Convertir le lacet en radians.
        double radians = lacetCalcul * acos(-1.0) / 180.0;

        double g, d;

        // Cas particulier : tete et source au meme endroit.
        if (dist == 0.0) {
            g = 1.0;
            d = 1.0;
        } else {
            // Calcul de la position laterale de la source.
            double c = (vx * cos(radians)
                       - vz * sin(radians)) / dist;

            // Gains des oreilles gauche et droite.
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        // Determiner le cote ou se trouve la source.
        string cote;

        if (d > 1.3 * g) {
            cote = "DROITE";
        } else if (g > 1.3 * d) {
            cote = "GAUCHE";
        } else {
            cote = "INCERTAIN";
        }

        // Arrondir les gains au millieme.
        long long gArrondi = llround(g * 1000.0);
        long long dArrondi = llround(d * 1000.0);

        // Memoriser le couple arrondi.
        couples.insert({gArrondi, dArrondi});

        // Afficher les gains avec trois decimales.
        cout << lacetAffiche << " "
             << fixed << setprecision(3)
             << g << " " << d << " "
             << cote << "\n";
    }

    // Afficher le nombre de couples differents.
    cout << "DIFFERENTES " << couples.size() << "\n";

    return 0;
}
