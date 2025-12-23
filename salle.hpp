#ifndef SALLE_HPP
#define SALLE_HPP

#include <string>

class Salle {
 
private:
    const int id;               //identifiant unique (jamais modifié)
    static int compteurID;      //gerer automatique  l'id
    std::string nom;            //nom de la salle
    std::string emplacement;    //adresse de la salle
    int capacite;               //capacite physique de la salle

public:
    // Constructeurs
    Salle(const int id, const std::string& nom, const std::string& emplacement, int capacite);
    Salle(const std::string& nom, const std::string& emplacement, int capacite);

    // Getters
    int getId() const;
    std::string getNom() const;
    std::string getEmplacement() const;
    int getCapacite() const;

    // Setters
    void setNom(const std::string& nom);
    void setEmplacement(const std::string& emplacement);
    void setCapacite(int capacite);
    static void setCompteurID(const int dernierID);
    // Affichage
    void afficherInfo() const;
};

#endif