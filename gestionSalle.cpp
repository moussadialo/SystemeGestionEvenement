#include <iostream>
#include "gestionSalle.hpp"
#include "salle.hpp"
#include <fstream>
#include <sstream>

using namespace std;

void GestionSalle::ajouterSalle(const std::string& nom, const std::string& emplacement, int capacite) {

    listeSalles.emplace_back(nom, emplacement, capacite);   
    cout << "Ajout de salle reussie " << endl;
}

void GestionSalle::listerSalles() {

    if(listeSalles.empty()) {
        cout << "Aucune salle disponible";
        return ;
    } 
    for(const auto& s : listeSalles) {
        s.afficherInfo();
    }
}
 
Salle* GestionSalle::rechercherSalle(int id) {
    for (auto& s : listeSalles) {
        if (s.getId() == id)
            return &s;
    }  
    return nullptr;
}

// bool GestionSalle::supprimerSalle(int id) {
//     for (auto it = listeSalles.begin(); it != listeSalle.end(); ++it) {
//         if (it->getId() == id) {
//             listeSalles.erase(it);
//             return true;
//         }
//     }
//     return false;
// }

// bool GestionSalle::modifierSalle(int id, const string& nouveauNom, const string& nouvelEmplacement, int nouvelleCapacite) 
// {
//     Salle* s = rechercherSalle(id);
//     if (!s) return false;

//     s->setNom(nouveauNom);
//     s->setEmplacement(nouvelEmplacement);
//     s->setCapacite(nouvelleCapacite);

//     return true;
// }

bool GestionSalle::sauvegarderDansFichier(const string& nomFichier) const {
    ofstream fichier(nomFichier); // Ouvre le fichier en ecriture
    if(!fichier.is_open()) { 
        cout << "Fichier introuvable";
        return false;
    }

    for(const auto& s : listeSalles) {
        fichier << s.getId() << ";"
                << s.getNom() << ";"
                << s.getEmplacement() << ";"
                << s.getCapacite() << "\n";
    }
    return true;
}

bool GestionSalle::chargerDepuisFichier(const std::string& nomFichier){
    ifstream fichier(nomFichier); // Ouverture du fichier en mode lecture

    if (!fichier.is_open()){
        cout << "Fichier introuvable\n";
        return false;
    }

    if (fichier.peek() == ifstream::traits_type::eof()) {
        cout << "Fichier vide";
        return false;
    }
    listeSalles.clear(); // on vide la liste des salles actuelle
    string ligne;
    int id, capacite; 
    string nom, emplacement;
    // Lecture du fichier ligne par ligne
    while(getline(fichier, ligne)) {
        
        stringstream ss(ligne); // Permet de decouper la ligne grace au caractere ';'
        string temp;


        // lecture de l'id salle
        getline(ss, temp, ';'); // lit jusqu'au premier ;
        id = stoi(temp); // convertit la string en entier

        getline(ss, nom, ';'); //lit le nom de la salle
        getline(ss, emplacement, ';'); // lit l'emplacement de la salle

        getline(ss, temp, ';'); // lit la capacite de la salle
        capacite = stoi(temp); // conversion en entier
       
        listeSalles.emplace_back(id, nom, emplacement, capacite);
        
    }
    Salle::setCompteurID(id);
    return true;
    
}