
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Hote {
    string ip;
    string code;
    long long derniere;
};

int main() {
    long long T;
    int N;

    cin >> T >> N;

    vector<Hote> hotes;

    int arrivees = 0;
    int partis = 0;

    for (int i = 0; i < N; i++) {
        long long t;
        string evenement;

        cin >> t >> evenement;

        // Retirer les hotes silencieux avant chaque evenement.
        for (size_t j = 0; j < hotes.size();) {
            long long age = t - hotes[j].derniere;

            if (age > T) {
                cout << t << " PARTI "
                     << hotes[j].ip << " "
                     << hotes[j].code << "\n";

                hotes.erase(hotes.begin() + j);
                partis++;
            } else {
                j++;
            }
        }

        if (evenement == "BALISE") {
            string ip, code;
            cin >> ip >> code;

            bool trouve = false;

            for (Hote& hote : hotes) {
                if (hote.ip == ip && hote.code == code) {
                    hote.derniere = t;
                    trouve = true;
                    break;
                }
            }

            if (!trouve) {
                hotes.push_back({ip, code, t});
                arrivees++;
            }
        } else if (evenement == "LISTE") {
            if (hotes.empty()) {
                cout << t << " VIDE\n";
            } else {
                for (const Hote& hote : hotes) {
                    cout << t << " HOTE "
                         << hote.ip << " "
                         << hote.code << " "
                         << t - hote.derniere << "\n";
                }
            }
        }
    }

    cout << "ARRIVEES " << arrivees
         << " PARTIS " << partis << "\n";

    return 0;
}
