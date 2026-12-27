
#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <cstring>

using namespace std;

string ecrire(float valeur, int precision) {
    char texte[64];

    snprintf(texte, sizeof(texte), "%.*g", precision, valeur);

    return string(texte);
}

int main() {
    int n;
    cin >> n;

    int perdus6 = 0;
    int differents6 = 0;
    int perdus9 = 0;
    int differents9 = 0;

    for (int i = 1; i <= n; i++) {
        string entree;
        cin >> entree;

        float v = strtof(entree.c_str(), nullptr);

        string t6 = ecrire(v, 6);
        float r6 = strtof(t6.c_str(), nullptr);
        string t6bis = ecrire(r6, 6);

        bool garde6 = (r6 == v);
        bool meme6 = (t6 == t6bis);

        string t9 = ecrire(v, 9);
        float r9 = strtof(t9.c_str(), nullptr);
        string t9bis = ecrire(r9, 9);

        bool garde9 = (r9 == v);
        bool meme9 = (t9 == t9bis);

        if (!garde6) {
            perdus6++;
        }

        if (!meme6) {
            differents6++;
        }

        if (!garde9) {
            perdus9++;
        }

        if (!meme9) {
            differents9++;
        }

        cout << i << " "
             << t6 << " "
             << (garde6 ? "GARDE" : "PERDU") << " "
             << (meme6 ? "MEME" : "DIFFERENT") << " "
             << t9 << " "
             << (garde9 ? "GARDE" : "PERDU") << " "
             << (meme9 ? "MEME" : "DIFFERENT") << '\n';
    }

    cout << "SIX PERDUS " << perdus6
         << " DIFFERENTS " << differents6 << '\n';

    cout << "NEUF PERDUS " << perdus9
         << " DIFFERENTS " << differents9 << '\n';

    return 0;
}
