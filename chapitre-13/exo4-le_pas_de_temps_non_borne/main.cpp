#include <iostream>
#include <cstdlib>
using namespace std;

int main() {
    //  Lecture de la vitesse et des limites
    long long v, B, D;
    cin >> v >> B >> D;

    // Lecture de l'instant initial et du nombre d'images
    long long t0;
    int N;
    cin >> t0 >> N;

    // Si aucune image n'est fournie
    if (N == 0) {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    // Initialisation des variables
    long long distanceSansBorne = 0;
    long long distanceAvecBorne = 0;

    long long sautSansBorne = 0;
    long long sautAvecBorne = 0;

    int imageSansBorne = 0;
    int imageAvecBorne = 0;

    int remplaces = 0;

    long long precedent = t0;

    // 4. Traitement de chaque image
    for (int i = 1; i <= N; i++) {

        long long t;
        int p;

        cin >> t >> p;

        // Calcul du pas de temps
        long long pas = t - precedent;

        // Mise a jour de l'instant precedent
        precedent = t;

        // Calcul sans borne
        long long deplacementSansBorne = v * pas * p;

        distanceSansBorne += deplacementSansBorne;

        // Calcul de la valeur absolue du deplacement
        long long valeurSansBorne = llabs(deplacementSansBorne);

        // Recherche du saut maximal sans borne
        if (valeurSansBorne > sautSansBorne) {
            sautSansBorne = valeurSansBorne;
            imageSansBorne = i;
        }

        // Application de la borne
        long long pasCorrige = pas;

        if (pas < 0 || pas > B) {
            pasCorrige = D;
            remplaces++;
        }

        // Calcul avec borne
        long long deplacementAvecBorne = v * pasCorrige * p;

        distanceAvecBorne += deplacementAvecBorne;

        long long valeurAvecBorne = llabs(deplacementAvecBorne);

        // Recherche du saut maximal avec borne
        if (valeurAvecBorne > sautAvecBorne) {
            sautAvecBorne = valeurAvecBorne;
            imageAvecBorne = i;
        }
    }

    // Affichage des resultats sans borne
    cout << "SANS_BORNE DISTANCE " << distanceSansBorne;

    cout << " SAUT " << sautSansBorne << " IMAGE ";

    if (sautSansBorne == 0) {
        cout << "AUCUNE\n";
    } else {
        cout << imageSansBorne << "\n";
    }

    //  Affichage des resultats avec borne
    cout << "AVEC_BORNE DISTANCE " << distanceAvecBorne;

    cout << " SAUT " << sautAvecBorne << " IMAGE ";

    if (sautAvecBorne == 0) {
        cout << "AUCUNE\n";
    } else {
        cout << imageAvecBorne << "\n";
    }

    //  Affichage du nombre de remplacements
    cout << "REMPLACES " << remplaces << "\n";

    return 0;
}
