
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

int main() {
    int F;
    long long sd, sr;
    long long td, tr;
    int N;

    cin >> F;
    cin >> sd >> sr;
    cin >> td >> tr;
    cin >> N;

    long long sommeD = 0;
    long long sommeR = 0;

    int faussesAlertes = 0;
    int vraisProblemes = 0;

    for (int i = 1; i <= N; i++) {
        long long d, r;
        cin >> d >> r;

        sommeD += d;
        sommeR += r;

        bool debugOK = (d * F <= 10000);
        bool releaseOK = (r * F <= 10000);

        string ED = debugOK ? "OK" : "TROP";
        string ER = releaseOK ? "OK" : "TROP";

        string verdict;

        if (debugOK && releaseOK) {
            verdict = "RIEN";
        }
        else if (!debugOK && releaseOK) {
            verdict = "FAUSSE_ALERTE";
            faussesAlertes++;
        }
        else if (!debugOK && !releaseOK) {
            verdict = "VRAI_PROBLEME";
        }
        else {
            verdict = "A_VERIFIER";
        }

        if (!releaseOK) {
            vraisProblemes++;
        }

        cout << i << " " << ED << " " << ER
             << " " << verdict << '\n';
    }

    cout << fixed << setprecision(2);

    cout << "TAILLE " << (double)sd / sr << '\n';
    cout << "DEMARRAGE " << (double)td / tr << '\n';

    if (N > 0 && sommeR != 0) {
        cout << "IMAGE " << (double)sommeD / sommeR << '\n';
    }

    cout << "FAUSSES_ALERTES " << faussesAlertes
         << " VRAIS_PROBLEMES " << vraisProblemes << '\n';

    return 0;
}
