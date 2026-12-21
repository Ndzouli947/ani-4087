
#include <iostream>
#include <iomanip>
#include <set>
#include <cstdint>

using namespace std;

int main() {
    uint64_t I, B;
    cin >> I >> B;

    int N;
    cin >> N;

    // Ensemble des numeros de paquets recus.
    set<uint64_t> numeros;

    for (int i = 0; i < N; i++) {
        uint64_t numero;
        cin >> numero;

        numeros.insert(numero);
    }

    // Nombre de numeros differents recus.
    uint64_t recus = numeros.size();

    // Nombre de doublons.
    uint64_t doublons = N - recus;

    // Cas particulier : aucun paquet recu.
    if (recus == 0) {
        cout << "RECUS 0\n";
        cout << "DOUBLONS 0\n";
        cout << "ATTENDUS 0\n";
        cout << "PERDUS 0\n";
        cout << "TAUX 0.00\n";
        cout << "RAFALE 0\n";
        cout << "SILENCE 0\n";
        cout << "VERDICT FLUIDE\n";

        return 0;
    }

    // Recuperer le plus petit et le plus grand numero.
    uint64_t minimum = *numeros.begin();
    uint64_t maximum = *numeros.rbegin();

    // Calculer les paquets attendus et perdus.
    uint64_t attendus = maximum - minimum + 1;
    uint64_t perdus = attendus - recus;

    // Calculer le taux en centiemes de pourcentage.
    uint64_t taux = (perdus * 10000 + attendus / 2)
                    / attendus;

    // Calculer la plus longue rafale de pertes.
    uint64_t rafaleMax = 0;

    uint64_t precedent = minimum;

    for (auto it = next(numeros.begin());
         it != numeros.end(); ++it) {

        uint64_t courant = *it;

        // Nombre de numeros absents entre deux numeros recus.
        uint64_t trou = courant - precedent - 1;

        if (trou > rafaleMax) {
            rafaleMax = trou;
        }

        precedent = courant;
    }

    // Calculer le silence maximal.
    uint64_t silence = (rafaleMax + 1) * I;

    // Determiner le verdict.
    string verdict = (silence > B) ? "FIGE" : "FLUIDE";

    // Afficher les resultats.
    cout << "RECUS " << recus << "\n";
    cout << "DOUBLONS " << doublons << "\n";
    cout << "ATTENDUS " << attendus << "\n";
    cout << "PERDUS " << perdus << "\n";

    cout << "TAUX "
         << taux / 100 << "."
         << setw(2) << setfill('0') << taux % 100
         << setfill(' ') << "\n";

    cout << "RAFALE " << rafaleMax << "\n";
    cout << "SILENCE " << silence << "\n";
    cout << "VERDICT " << verdict << "\n";

    return 0;
}
