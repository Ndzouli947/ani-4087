
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

using namespace std;

// Calculer le gain selon le modele choisi.
double calculerGain(const string& modele,
                    double minDist,
                    double maxDist,
                    double c,
                    double dist) {

    double gain = 1.0;

    if (modele == "INVERSE") {

        if (dist < minDist) {
            gain = 1.0;
        }
        else if (dist > maxDist) {
            gain = 0.0;
        }
        else {
            gain = minDist /
                   (minDist + c * (dist - minDist));
        }
    }

    else if (modele == "LINEAIRE") {

        gain = 1.0 -
               c * (dist - minDist) /
               (maxDist - minDist);

        gain = max(0.0, min(1.0, gain));
    }

    else if (modele == "EXPONENTIEL") {

        if (dist < minDist) {
            gain = 1.0;
        }
        else {
            gain = pow(dist / minDist, -c);
        }

        gain = max(0.0, min(1.0, gain));
    }

    else if (modele == "AUCUN") {
        gain = 1.0;
    }

    return gain;
}

int main() {

    int K;
    cin >> K;

    // Lire les configurations.
    vector<string> modeles(K);
    vector<double> minimums(K);
    vector<double> maximums(K);
    vector<double> chutes(K);

    for (int i = 0; i < K; i++) {
        cin >> modeles[i]
            >> minimums[i]
            >> maximums[i]
            >> chutes[i];

        // Convertir la chute en valeur reelle.
        chutes[i] /= 100.0;
    }

    // Lire les distances.
    int N;
    cin >> N;

    vector<double> distances(N);

    for (int j = 0; j < N; j++) {
        cin >> distances[j];
    }

    // Afficher les resultats avec trois decimales.
    cout << fixed << setprecision(3);

    // Traiter chaque configuration.
    for (int i = 0; i < K; i++) {

        double gainMin = 1.0;
        double gainMax = 0.0;

        for (int j = 0; j < N; j++) {

            // Calcul du gain brut.
            double gain = calculerGain(
                modeles[i],
                minimums[i],
                maximums[i],
                chutes[i],
                distances[j]
            );

            // Arrondir au millieme.
            gain = round(gain * 1000.0) / 1000.0;

            // Mettre a jour les extrema.
            gainMin = min(gainMin, gain);
            gainMax = max(gainMax, gain);

            // Afficher le resultat.
            cout << i + 1 << " "
                 << distances[j] << " "
                 << gain << "\n";
        }

        // Calculer l'ecart sur les gains arrondis.
        double ecart = gainMax - gainMin;

        cout << i + 1 << " ECART "
             << ecart << "\n";
    }

    return 0;
}
