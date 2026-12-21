#include <iostream>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>

int main() {
    long long B, D, W;
    std::cin >> B >> D >> W;

    long long t1, t2;
    long long x1, x2;
    std::cin >> t1 >> x1 >> t2 >> x2;

    int M;
    std::cin >> M;

    // Vitesse en mm/ms, calculee en nombre a virgule (pas de division entiere)
    double v = static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

    int dehorsSans = 0;
    int dehorsAvec = 0;

    for (int i = 0; i < M; ++i) {
        long long u;
        std::cin >> u;

        long long e = u - t2;                 // silence ecoule
        long long eBorne = std::min(e, B);    // la borne s'applique au temps, avant de multiplier

        long long xSans = std::llround(x2 + v * static_cast<double>(e));
        long long xAvec = std::llround(x2 + v * static_cast<double>(eBorne));

        bool dSans = std::llabs(xSans) > W;
        bool dAvec = std::llabs(xAvec) > W;

        std::cout << u << " SANS " << xSans << " " << (dSans ? "DEHORS" : "DEDANS");
        if (e > D) {
            std::cout << " AVEC ABSENT";
        } else {
            std::cout << " AVEC " << xAvec << " " << (dAvec ? "DEHORS" : "DEDANS");
            if (dAvec) ++dehorsAvec;
        }
        std::cout << "\n";
        if (dSans) ++dehorsSans;
    }

    std::cout << "DEHORS SANS " << dehorsSans << " AVEC " << dehorsAvec << "\n";
    return 0;
}
