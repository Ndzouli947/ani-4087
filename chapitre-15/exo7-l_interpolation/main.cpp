
#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

struct Pose {
    int t;
    int x;
    int l;
};

double normaliserLacet(double angle) {
    angle = fmod(angle, 360.0);

    if (angle < 0) {
        angle += 360.0;
    }

    return angle;
}

int main() {
    int N;
    cin >> N;

    vector<Pose> poses(N);

    for (int i = 0; i < N; i++) {
        cin >> poses[i].t >> poses[i].x >> poses[i].l;
    }

    int M;
    cin >> M;

    vector<int> instants(M);

    for (int i = 0; i < M; i++) {
        cin >> instants[i];
    }

    int indiceBrut = 0;

    double sautMaxBrut = 0.0;
    double sautMaxLisse = 0.0;

    double positionBrutPrecedente = 0.0;
    double positionLissePrecedente = 0.0;

    for (int i = 0; i < M; i++) {
        int u = instants[i];

        // Recherche de la dernière pose reçue
        while (indiceBrut + 1 < N &&
               poses[indiceBrut + 1].t <= u) {
            indiceBrut++;
        }

        int xb = poses[indiceBrut].x;
        int lb = poses[indiceBrut].l;

        double xLisse;
        double lLisse;

        // Interpolation de la position et du lacet
        if (u <= poses[0].t) {
            xLisse = poses[0].x;
            lLisse = poses[0].l;
        }
        else if (u >= poses[N - 1].t) {
            xLisse = poses[N - 1].x;
            lLisse = poses[N - 1].l;
        }
        else {
            int j = 0;

            while (j + 1 < N && poses[j + 1].t <= u) {
                j++;
            }

            const Pose& A = poses[j];
            const Pose& B = poses[j + 1];

            double f = static_cast<double>(u - A.t) /
                       static_cast<double>(B.t - A.t);

            xLisse = A.x + f * (B.x - A.x);

            double ecart = fmod(
                B.l - A.l + 540.0,
                360.0
            ) - 180.0;

            lLisse = normaliserLacet(A.l + f * ecart);
        }

        // Calcul des sauts entre deux images successives
        if (i > 0) {
            double sautBrut = abs(
                static_cast<double>(xb) - positionBrutPrecedente
            );

            double sautLisse = abs(
                xLisse - positionLissePrecedente
            );

            if (sautBrut > sautMaxBrut) {
                sautMaxBrut = sautBrut;
            }

            if (sautLisse > sautMaxLisse) {
                sautMaxLisse = sautLisse;
            }
        }

        // Affichage de la pose
        cout << u
             << " BRUT " << xb << " " << lb
             << " LISSE "
             << fixed << setprecision(1)
             << xLisse << " " << lLisse << '\n';

        positionBrutPrecedente = xb;
        positionLissePrecedente = xLisse;
    }

    cout << "SAUT_MAX BRUT "
         << fixed << setprecision(1) << sautMaxBrut
         << " LISSE " << sautMaxLisse << '\n';

    return 0;
}
