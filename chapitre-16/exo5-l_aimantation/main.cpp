#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

struct Point {
    long long x;
    long long z;
};

struct Mur {
    Point debut;
    Point fin;
};

long long aimanter(long long valeur, long long pas) {
    long long reste = valeur % pas;
    long long resultat = valeur - reste;
    long long seuil = pas / 2 + pas % 2;

    if (abs(reste) >= seuil) {
        resultat += (valeur >= 0 ? pas : -pas);
}
    return resultat;
}

int main() {
    long long pas;
    int n;

    cin >> pas >> n;

    vector<Mur> murs;

    for (int i = 0; i < n; i++) {
        string mode;
        long long x1, z1, x2, z2;

        cin >> mode >> x1 >> z1 >> x2 >> z2;

        if (mode == "AIMANTE") {
            x1 = aimanter(x1, pas);
            z1 = aimanter(z1, pas);
            x2 = aimanter(x2, pas);
            z2 = aimanter(z2, pas);
        }

        Mur mur;
        mur.debut = {x1, z1};
        mur.fin = {x2, z2};

        murs.push_back(mur);
    }

    for (int i = 0; i < n; i++) {
        cout << i + 1 << " "
             << murs[i].debut.x << " "
             << murs[i].debut.z << " "
             << murs[i].fin.x << " "
             << murs[i].fin.z << '\n';
    }

    int joints = 0;
    long long fenteMax = 0;

    for (int i = 0; i < n; i++) {
        const Point& fin = murs[i].fin;
        const Point& debutSuivant = murs[(i + 1) % n].debut;

        long long ex = debutSuivant.x - fin.x;
        long long ez = debutSuivant.z - fin.z;

        if (ex == 0 && ez == 0) {
            joints++;
        }

        long long distance = static_cast<long long>(
            sqrt(
                static_cast<long double>(ex) * ex +
                static_cast<long double>(ez) * ez
            )
        );

        if (distance > fenteMax) {
            fenteMax = distance;
        }
    }

    cout << "JOINTS " << joints << " SUR " << n << '\n';
    cout << "FENTE_MAX " << fenteMax << '\n';

    return 0;
}
