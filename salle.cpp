#include "salle.hpp"
#include <iostream>
#include <string>

using namespace std; 

int Salle::compteurID = 0;
 
// Constructeurs id
Salle::Salle(const string& nom, const string& emplacement, int capacite)
    : id(++compteurID), nom(nom), emplacement(emplacement), capacite(capacite) {}
 
// Constructeur avec id
Salle::Salle(const int id, const string& nom, const string& emplacement, int capacite)
    : id(id), nom(nom), emplacement(emplacement), capacite(capacite) {}

// GETTERS
int Salle::getId() const { return id; }
string Salle::getNom() const { return nom; }
string Salle::getEmplacement() const { return emplacement; }
int Salle::getCapacite() const { return capacite; }

// SETTERS
void Salle::setNom(const string& nom) { this->nom = nom; }
void Salle::setEmplacement(const string& emplacement) { this->emplacement = emplacement; }

void Salle::setCapacite(int capacite) {
    if (capacite > 0) { // Petite sécurité bonus !
        this->capacite = capacite;
    } else {
        cout << "Erreur : La capacite doit etre positive." << endl;
    }
}
void Salle::setCompteurID(const int dernierID) { compteurID = dernierID; }

// AFFICHAGE
void Salle::afficherInfo() const {
    cout << "\n[ID : " << id << "]" <<endl;
    cout << "NOM : " << nom << " (" << emplacement << ")" << endl;
    cout << "CAPACITE PHYSIQUE : " << capacite << endl;
}