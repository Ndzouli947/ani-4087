#include <cctype>
#include <iostream>
#include <set>
#include <string>
#include <utility>

std::string normaliser(std::string chemin)
{
    for (char& c : chemin)
    {
        if (c == '\\')
        {
            c = '/';
        }
        else
        {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    while (!chemin.empty() && chemin.back() == '/')
    {
        chemin.pop_back();
    }
    return chemin;
}

// Retourne ce qui précède le dernier /.
std::string dossier(const std::string& chemin)
{
    const std::size_t position = chemin.rfind('/');
    if (position == std::string::npos)
    {
        return "";
    }
    return chemin.substr(0, position);
}

int main()
{
    std::string machineTravail;
    std::string depot;
    int nombreCopies = 0;
    if (!(std::cin >> machineTravail >> depot >> nombreCopies))
    {
        return 1;
    }
    depot = normaliser(depot);

    std::set<std::pair<std::string, std::string>> endroits;
    bool toutesIci = true;
    bool copieDansDepot = false;

    for (int i = 1; i <= nombreCopies; ++i)
    {
        std::string machine;
        std::string chemin;
        std::cin >> machine >> chemin;
        chemin = normaliser(chemin);

        const bool ici = (machine == machineTravail);
        const bool dansDepot = ici && chemin.rfind(depot + "/", 0) == 0;

        toutesIci = toutesIci && ici;
        copieDansDepot = copieDansDepot || dansDepot;
        endroits.insert({machine, dossier(chemin)});

        std::cout << i << ' ' << (ici ? "ICI" : "AILLEURS") << ' '
                  << (dansDepot ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT") << '\n';
    }

    std::string machineMotDePasse;
    std::string cheminMotDePasse;
    std::cin >> machineMotDePasse >> cheminMotDePasse;
    cheminMotDePasse = normaliser(cheminMotDePasse);

    const bool manqueEndroits = endroits.size() < 3;
    const bool motDePasseACote =
        endroits.count({machineMotDePasse, dossier(cheminMotDePasse)}) > 0;

    std::cout << "ENDROITS " << endroits.size() << '\n';
    if (manqueEndroits)
    {
        std::cout << "MANQUE_ENDROITS\n";
    }
    if (toutesIci)
    {
        std::cout << "AUCUNE_COPIE_AILLEURS\n";
    }
    if (motDePasseACote)
    {
        std::cout << "MOT_DE_PASSE_A_COTE\n";
    }

    const bool valide = !manqueEndroits && !toutesIci && !motDePasseACote
                        && !copieDansDepot;
    std::cout << (valide ? "FICHE_VALIDE" : "FICHE_A_REPRENDRE") << '\n';
    return 0;
}
