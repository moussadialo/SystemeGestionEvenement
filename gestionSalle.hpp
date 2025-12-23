#ifndef GESTION_SALLE_HPP
#define GESTION_SALLE_HPP

#include "salle.hpp"
#include <vector>
#include <string>

class GestionSalle {

private:
    std::vector<Salle> listeSalles;

public:
    
    void ajouterSalle(const std::string& nom, const std::string& emplacement, int capacite);
    void listerSalles();
    Salle* rechercherSalle(int id);
    bool chargerDepuisFichier(const std::string& nomFichier);
    bool sauvegarderDansFichier(const std::string& nomFichier) const;
    
};
#endif