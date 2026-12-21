#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    long long moi;
    std::string mode;
    std::cin >> moi >> mode;

    long long ex, ey, ez;
    std::cin >> ex >> ey >> ez;

    int nbCouleurs;
    std::cin >> nbCouleurs;
    std::vector<std::string> couleurs(nbCouleurs);
    for (int i = 0; i < nbCouleurs; ++i) {
        std::cin >> couleurs[i];
    }

    int n;
    std::cin >> n;

    // Avant et droite vus de dessus, en (x, z), pour k = 0, 1, 2, 3
    const int avantX[4] = {0, -1, 0, 1};
    const int avantZ[4] = {-1, 0, 1, 0};
    const int droiteX[4] = {1, 0, -1, 0};
    const int droiteZ[4] = {0, -1, 0, 1};

    std::map<long long, int> rangs;
    int dessines = 0;
    bool uni = false;

    for (int i = 0; i < n; ++i) {
        long long id, hx, hy, hz, lacet;
        std::cin >> id >> hx >> hy >> hz >> lacet;

        if (mode == "FILTRE" && id == moi) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        // Rang de couleur : premiere apparition dessinee
        if (rangs.find(id) == rangs.end()) {
            int nouveauRang = static_cast<int>(rangs.size());
            rangs[id] = nouveauRang;
        }
        int rang = rangs[id];

        // Reste positif de k par 4
        int k = static_cast<int>(((lacet % 4) + 4) % 4);

        long long rx = hx + 100 * avantX[k];
        long long rz = hz + 100 * avantZ[k];

        std::cout << id << " COULEUR " << couleurs[rang % nbCouleurs]
                  << " REGARD " << rx << " " << hy << " " << rz << "\n";

        ++dessines;

        // Vos yeux sont-ils dans le cube de cette tete ?
        long long vx = ex - hx;
        long long vy = ey - hy;
        long long vz = ez - hz;
        long long g = vx * droiteX[k] + vz * droiteZ[k];
        long long f = vx * avantX[k] + vz * avantZ[k];
        long long ag = g < 0 ? -g : g;
        long long ay = vy < 0 ? -vy : vy;
        long long af = f < 0 ? -f : f;
        if (ag < 90 && ay < 110 && af < 100) {
            uni = true;
        }
    }

    std::cout << "DESSINES " << dessines << " CUBES " << 3 * dessines << "\n";
    std::cout << (uni ? "ECRAN UNI" : "ECRAN NORMAL") << "\n";
    return 0;
}
