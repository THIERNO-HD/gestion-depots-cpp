#ifndef __UTIL__
    #define __UTIL__

    #include <vector>
    #include "Depot.hpp"


    void afficher_menus();
    void principale();
    void chargement();
    void gestionnaire(int nb);
    bool supprimerDepot(std::vector<Depot>& depot, int code);
    void sauvegarderDepots(std::vector<Depot>& depot);
    bool modifierDepot(std::vector<Depot>& depot, int code);

#endif