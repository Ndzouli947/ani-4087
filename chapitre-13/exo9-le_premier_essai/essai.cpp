#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Mouvement {
    int debut;
    string genre;
};

struct Segment {
    int debut, fin;
    string genre, risque;
};

string obtenirRisque(const string& genre) {
    if (genre == "TETE" || genre == "MARCHE") return "NUL";
    if (genre == "CONSTANTE") return "FAIBLE";
    if (genre == "ACCELERE" || genre == "VERTICAL") return "FORT";
    return "TRES_FORT"; // ROTATION ou SUBI
}

int main() {
    int T, N;
    cin >> T >> N;

    vector<Mouvement> mouvements;
    int premierSigne = -1;

    for (int i = 0; i < N; i++) {
        int t;
        string type, genre;
        cin >> t >> type >> genre;

        if (type == "MOUVEMENT") {
            mouvements.push_back({t, genre});
        } else if (type == "SIGNE" && premierSigne == -1) {
            premierSigne = t;
        }
    }

    vector<Segment> segments;
    for (int i = 0; i < (int)mouvements.size(); i++) {
        int debut = mouvements[i].debut;
        int fin = (i + 1 < (int)mouvements.size())
                    ? mouvements[i + 1].debut : T;
        segments.push_back({debut, fin, mouvements[i].genre,
                            obtenirRisque(mouvements[i].genre)});
    }

    if (segments.empty()) {
        cout << "SEGMENT AUCUN\n";
    } else {
        for (const Segment& s : segments) {
            cout << "SEGMENT " << s.debut << " " << s.fin << " "
                 << s.genre << " " << s.risque << "\n";
        }
    }

    int arret = (premierSigne == -1) ? T : premierSigne;

    if (premierSigne == -1) {
        cout << "PREMIER_SIGNE AUCUN\n";
    } else {
        string genreAuSigne = "AUCUN";
        for (const Segment& s : segments) {
            if (s.debut <= premierSigne && premierSigne < s.fin) {
                genreAuSigne = s.genre;
                break;
            }
        }
        cout << "PREMIER_SIGNE " << premierSigne << " "
             << genreAuSigne << "\n";
    }

    cout << "ARRET " << arret << "\n";

    int conflit = 0;
    for (const Segment& s : segments) {
        if (s.risque == "FORT" || s.risque == "TRES_FORT") {
            int finAvantArret = min(s.fin, arret);
            if (finAvantArret > s.debut)
                conflit += finAvantArret - s.debut;
        }
    }

    cout << "CONFLIT " << conflit << "\n";
    cout << "DE_TROP " << T - arret << "\n";
    return 0;
}
