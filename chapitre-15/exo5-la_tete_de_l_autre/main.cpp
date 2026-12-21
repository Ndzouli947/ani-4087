
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

struct Vecteur {
    double x, y, z;
};

struct Quaternion {
    double x, y, z, w;
};

Vecteur produitVectoriel(const Vecteur& p, const Vecteur& q) {
    return {
        p.y * q.z - p.z * q.y,
        p.z * q.x - p.x * q.z,
        p.x * q.y - p.y * q.x
    };
}

Vecteur tourner(const Quaternion& q, const Vecteur& v) {
    Vecteur u = {q.x, q.y, q.z};

    Vecteur c1 = produitVectoriel(u, v);
    Vecteur c2 = produitVectoriel(u, c1);

    return {
        v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
        v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
        v.z + 2.0 * q.w * c1.z + 2.0 * c2.z
    };
}

long long millieme(double valeur) {
    return llround(valeur * 1000.0);
}

void afficherVecteur(const Vecteur& v) {
    cout << millieme(v.x) << " "
         << millieme(v.y) << " "
         << millieme(v.z);
}

int main() {
    string ordre;
    cin >> ordre;

    int N;
    cin >> N;

    if (N == 0) {
        cout << "ERREURS 0 SUR 0\n";
        return 0;
    }

    const double PI = acos(-1.0);

    const Vecteur avant = {0.0, 0.0, -1.0};
    const Vecteur haut = {0.0, 1.0, 0.0};

    int erreurs = 0;

    for (int i = 1; i <= N; i++) {
        int a, b;
        cin >> a >> b;

        double ha = (a * PI / 180.0) / 2.0;
        double hb = (b * PI / 180.0) / 2.0;

        Quaternion envoye = {
            cos(ha) * sin(hb),
            sin(ha) * cos(hb),
            -sin(ha) * sin(hb),
            cos(ha) * cos(hb)
        };

        Quaternion recu;

        if (ordre == "XYZW") {
            recu = envoye;
        } else {
            recu.w = envoye.x;
            recu.x = envoye.y;
            recu.y = envoye.z;
            recu.z = envoye.w;
        }

        Vecteur avantEnvoye = tourner(envoye, avant);
        Vecteur hautEnvoye = tourner(envoye, haut);

        Vecteur avantRecu = tourner(recu, avant);
        Vecteur hautRecu = tourner(recu, haut);

        long long ax = millieme(avantEnvoye.x);
        long long ay = millieme(avantEnvoye.y);
        long long az = millieme(avantEnvoye.z);

        long long hx = millieme(hautEnvoye.x);
        long long hy = millieme(hautEnvoye.y);
        long long hz = millieme(hautEnvoye.z);

        long long rax = millieme(avantRecu.x);
        long long ray = millieme(avantRecu.y);
        long long raz = millieme(avantRecu.z);

        long long rhx = millieme(hautRecu.x);
        long long rhy = millieme(hautRecu.y);
        long long rhz = millieme(hautRecu.z);

        cout << i << " ENVOYE "
             << ax << " " << ay << " " << az << " "
             << hx << " " << hy << " " << hz << "\n";

        bool avantIdentique =
            ax == rax && ay == ray && az == raz;

        bool hautIdentique =
            hx == rhx && hy == rhy && hz == rhz;

        string verdict;

        if (avantIdentique && hautIdentique) {
            verdict = "JUSTE";
        } else if (!avantIdentique) {
            verdict = "FAUX";
        } else {
            verdict = "RENVERSE";
        }

        cout << i << " RECU "
             << rax << " " << ray << " " << raz << " "
             << rhx << " " << rhy << " " << rhz << " "
             << verdict << "\n";

        if (verdict != "JUSTE") {
            erreurs++;
        }
    }

    cout << "ERREURS " << erreurs << " SUR " << N << "\n";

    return 0;
}
