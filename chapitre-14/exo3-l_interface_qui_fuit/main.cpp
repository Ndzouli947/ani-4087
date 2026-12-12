
#include <iostream>
#include <cstdlib>
using namespace std;

// Calcul du pas de rotation
long long calculerPas(long long ecart) {
    long long pas = ecart / 2;

    // Éviter de rester bloqué à un degré
    if (pas == 0 && ecart != 0) {
        if (ecart > 0) {
            pas = 1;
        } else {
            pas = -1;
        }
    }

    return pas;
}

int main() {
    long long A, T, K;
    cin >> A >> T >> K;

    long long lacetM = 0;
    long long lacetT = 0;

    long long ecartM = A;
    long long ecartT = A;

    long long mondeLu = -1;
    long long teteLu = -1;

    for (long long t = 0; t <= K; t++) {

        // À partir de l'essai 1, effectuer les rotations
        if (t > 0) {

            // Simulation : compteur ancré au monde
            long long pasM = calculerPas(ecartM);

            lacetM += pasM;
            ecartM = A - lacetM;

            // Simulation : compteur ancré à la tête
            long long pasT = calculerPas(ecartT);

            lacetT += pasT;
            ecartT = A;
        }

        // Vérifier la première lecture du compteur au monde
        if (mondeLu == -1 && llabs(ecartM) <= T) {
            mondeLu = t;
        }

        // Vérifier la première lecture du compteur à la tête
        if (teteLu == -1 && llabs(ecartT) <= T) {
            teteLu = t;
        }

        // Afficher les deux simulations
        cout << t << " "
             << lacetM << " "
             << ecartM << " "
             << lacetT << " "
             << ecartT << "\n";
    }

    // Résultat du compteur ancré au monde
    if (mondeLu == -1) {
        cout << "MONDE JAMAIS\n";
    } else {
        cout << "MONDE LU " << mondeLu << "\n";
    }

    // Résultat du compteur ancré à la tête
    if (teteLu == -1) {
        cout << "TETE JAMAIS\n";
    } else {
        cout << "TETE LU " << teteLu << "\n";
    }

    return 0;
}
