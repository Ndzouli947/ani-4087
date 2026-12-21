
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdint>

using namespace std;

// Decoder un entier de 32 bits en ordre Big Endian.
uint64_t decoder(const string octets[], int debut) {
    uint64_t valeur = 0;

    for (int i = 0; i < 4; i++) {
        unsigned int octet = stoul(octets[debut + i], nullptr, 16);

        valeur = (valeur << 8) | octet;
    }

    return valeur;
}

int main() {
    uint64_t M;
    cin >> M;

    int N;
    cin >> N;

    int recus = 0;
    int soi = 0;
    int invalides = 0;

    for (int i = 1; i <= N; i++) {
        int n;
        cin >> n;

        // Lire tous les octets du paquet.
        string octets[8];

        for (int j = 0; j < n; j++) {
            string octet;
            cin >> octet;

            if (j < 8) {
                octets[j] = octet;
            }
        }

        // Un paquet doit contenir exactement 8 octets.
        if (n != 8) {
            cout << i << " INVALIDE\n";
            invalides++;
            continue;
        }

        // Decoder l'identifiant et le compteur.
        uint64_t identifiant = decoder(octets, 0);
        uint64_t compteur = decoder(octets, 4);

        // Verifier si le paquet vient de soi-meme.
        if (identifiant == M) {
            cout << i << " SOI\n";
            soi++;
        }
        else {
            cout << i << " "
                 << identifiant << " "
                 << compteur << "\n";

            recus++;
        }
    }

    // Afficher le bilan final.
    cout << "RECUS " << recus
         << " SOI " << soi
         << " INVALIDES " << invalides << "\n";

    return 0;
}
