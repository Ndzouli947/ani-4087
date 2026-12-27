
#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <queue>
#include <vector>
#include <functional>

using namespace std;

struct Lieu {
    int prochain = 1;

    map<int, string> elements;
    unordered_map<string, int> identifiants;

    priority_queue<int, vector<int>, greater<int>> libres;

    int ajouter(const string& nom, bool reutiliser) {
        int id;

        if (reutiliser && !libres.empty()) {
            id = libres.top();
            libres.pop();
        } else {
            id = prochain++;
        }

        elements[id] = nom;
        identifiants[nom] = id;

        return id;
    }

    void supprimer(const string& nom, bool reutiliser) {
        int id = identifiants[nom];

        elements.erase(id);
        identifiants.erase(nom);

        if (reutiliser) {
            libres.push(id);
        }
    }

    string retrouver(int id) const {
        auto it = elements.find(id);

        if (it == elements.end()) {
            return "ABSENT";
        }

        return it->second;
    }
};

struct CommandeGardee {
    string nom;
    int idStable;
    int idReutilise;
};

int main() {
    int n;
    cin >> n;

    Lieu stable;
    Lieu reutilise;

    vector<CommandeGardee> commandes;
    int erreurs = 0;

    for (int i = 0; i < n; i++) {
        string operation;
        cin >> operation;

        if (operation == "AJOUT") {
            string nom;
            cin >> nom;

            stable.ajouter(nom, false);
            reutilise.ajouter(nom, true);
        }

        else if (operation == "SUPPR") {
            string nom;
            cin >> nom;

            stable.supprimer(nom, false);
            reutilise.supprimer(nom, true);
        }

        else if (operation == "GARDE") {
            string nom;
            cin >> nom;

            commandes.push_back({
                nom,
                stable.identifiants[nom],
                reutilise.identifiants[nom]
            });
        }

        else if (operation == "RETROUVE") {
            int g;
            cin >> g;

            const CommandeGardee& commande = commandes[g - 1];

            string nomStable =
                stable.retrouver(commande.idStable);

            string nomReutilise =
                reutilise.retrouver(commande.idReutilise);

            cout << g << " STABLE " << nomStable
                 << " REUTILISE " << nomReutilise << '\n';

            if (nomReutilise != "ABSENT" &&
                nomReutilise != commande.nom) {
                erreurs++;
            }
        }
    }

    if (stable.elements.empty()) {
        cout << "AUCUN\n";
    } else {
        for (const auto& element : stable.elements) {
            cout << element.first << " "
                 << element.second << '\n';
        }
    }

    cout << "PROCHAIN " << stable.prochain << '\n';
    cout << "ERREURS " << erreurs << '\n';

    return 0;
}
