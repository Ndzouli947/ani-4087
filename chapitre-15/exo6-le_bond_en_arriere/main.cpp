
#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;

    int dernierSans = -1;
    int dernierAvec = -1;

    int positionSans = 0;
    int positionAvec = 0;

    int bondsSans = 0;
    int bondsAvec = 0;

    int reculMaxSans = 0;
    int reculMaxAvec = 0;

    int desordre = 0;
    int jetes = 0;

    int plusGrandRecu = -1;

    for (int i = 1; i <= N; i++) {
        int n, x;
        cin >> n >> x;

        // Détection du désordre
        if (n < plusGrandRecu) {
            desordre++;
        }

        plusGrandRecu = max(plusGrandRecu, n);

        // Récepteur SANS : applique tous les paquets
        if (dernierSans != -1 && n < dernierSans) {
            bondsSans++;
        }

        if (dernierSans != -1) {
            reculMaxSans = max(
                reculMaxSans,
                positionSans - x
            );
        }

        dernierSans = n;
        positionSans = x;

        // Récepteur AVEC : rejette les paquets en retard
        bool applique = (dernierAvec == -1 || n >= dernierAvec);

        cout << i << " " << n << " SANS " << x << " AVEC ";

        if (applique) {
            if (dernierAvec != -1 && n < dernierAvec) {
                bondsAvec++;
            }

            if (dernierAvec != -1) {
                reculMaxAvec = max(
                    reculMaxAvec,
                    positionAvec - x
                );
            }

            dernierAvec = n;
            positionAvec = x;

            cout << x << '\n';
        } else {
            jetes++;
            cout << "JETE\n";
        }
    }

    cout << "BONDS SANS " << bondsSans
         << " AVEC " << bondsAvec << '\n';

    cout << "RECUL_MAX SANS " << reculMaxSans
         << " AVEC " << reculMaxAvec << '\n';

    cout << "DESORDRE " << desordre
         << " SUR " << N << '\n';

    cout << "JETES " << jetes << '\n';

    return 0;
}
