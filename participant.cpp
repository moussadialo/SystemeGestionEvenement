#include "participant.hpp"
#include <iostream>
#include <string>
using namespace std;

// Initialisation du compteur statique (OBLIGATOIRE)
int Participant::compteurID = 0;

// Constructeur
Participant::Participant(const string& nomComplet, const string& email,const int age, const string& statut)
    : id(++compteurID), nomComplet(nomComplet), email(email), age(age), statut(statut) {}
 
Participant::Participant(const int id, const string& nomComplet, const string& email,const int age, const string& statut)
    : id(id), nomComplet(nomComplet), email(email), age(age), statut(statut) {}


// Getters
int Participant::getId() const {
    return id;
}

string Participant::getNomComplet() const {
    return nomComplet;
}

string Participant::getEmail() const {
    return email;
}

int Participant::getAge() const {
    return age;
}

string Participant::getStatut() const {
    return statut;
}

// Setters
void Participant::setNomComplet(const string& nomComplet) {
    this->nomComplet = nomComplet;
}

void Participant::setEmail(const string& email) {
   this->email = email;
}

void Participant::setAge(const int age) {
    this->age = age;
}

void Participant::setStatut(const string& statut) {
    this->statut = statut;
}

void Participant::setCompteurID(const int dernierID) { compteurID = dernierID; }

// Deux participants sont egaux si ils sont le meme email
bool Participant::operator==(const Participant& autre) const {
    return this->email == autre.email;
}

// Tri par nom alphabétique
bool Participant::operator<(const Participant& other) const {
    return this->nomComplet < other.nomComplet;
}

// Égalité (basée sur l'email)
bool Participant::operator==(const Participant& other) const {
    return this->email == other.email;
}

// Affichage propre
std::ostream& operator<<(std::ostream& os, const Participant& p) {
    os << "   - [" << p.id << "] " << p.nomComplet 
         << " (" << p.statut << ") -> " << p.email << endl;
    return os;
}

// Affichage
void Participant::afficherInfo() const {
    cout << "   - [" << id << "] " << nomComplet 
         << " (" << statut << ") -> " << email << endl;
}
