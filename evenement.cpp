#include "evenement.hpp"
#include <string>
#include <iostream>

using namespace std;

// Init du compteur
int Evenement::compteurID = 0;

// ==========================================
// IMPLÉMENTATION MÈRE : EVENEMENT
// ==========================================

// Constructeur Création
Evenement::Evenement(const string& titre, const string& date,const int duree, const int maxParticipant, Salle* salle)
    : id(++compteurID), titre(titre), date(date), duree(duree), maxParticipant(maxParticipant), salle(salle) {}

// Constructeur Chargement
Evenement::Evenement(const int id,const string& titre, const string& date, const int duree, const int maxParticipant, Salle* salle)
    : id(id), titre(titre), date(date), duree(duree), maxParticipant(maxParticipant), salle(salle) {}

Evenement::~Evenement() {
    // Le vecteur participants se nettoie tout seul
    // On ne fait pas "delete lieu" car la salle appartient à GestionSalle, pas à l'événement !
}

// --- GETTERS ---
int Evenement::getId() const { return id; }
string Evenement::getTitre() const { return titre; }
string Evenement::getDate() const { return date; }
int Evenement::getDuree() const { return duree; }
Salle* Evenement::getSalle() const { return salle; }
int Evenement::getMaxParticipant() const { return maxParticipant; }
const vector<Participant>& Evenement::getParticipants() const { return participants; }

// --- SETTERS ---
void Evenement::setCompteurID(int dernierID) { compteurID = dernierID; }
void Evenement::setTitre(const string& titre) { this->titre = titre; }
void Evenement::setDate(const string& date) { this->date = date; }
void Evenement::setDuree(const int duree) { this->duree = duree; }
void Evenement::setSalle(Salle* salle) { this->salle = salle; }
void Evenement::setMaxParticipant(const int max) { this->maxParticipant = max; }

// --- GESTION PARTICIPANTS ---
bool Evenement::ajouterParticipant(const Participant& p) {

    for(const auto& existant : participants) {
        if (existant == p) {
            cout << ">> Ce participant est deja inscrit !" << endl;
            return false;
        }
    }

    // // Verifie si 'p' existe deja dans le vecteur 'participants'
    // auto it = std::find(participants.begin(), participants.end(), p);

    // if (it != participants.end()) {
    //     cout << ">> ERREUR : Deja inscrit !" << endl;
    //     return false;
    // }

    // Verification de la capacite maximale de l'evenement
    if (participants.size() >= maxParticipant) {
        cout << ">> Complet ! Jauge maximale atteinte (" << maxParticipant << " pers)." << endl;
        return false;
    }

    // Vérification de la capacité de la salle
    if (salle != nullptr) {
        if (participants.size() >= salle->getCapacite()) {
            cout << ">> La salle est complete (" << salle->getCapacite() << " max) !" << endl;
            return false;
        }
    }
    participants.push_back(p);
    return true;
}

bool Evenement::supprimerParticipant(int idParticipant) {
    for (size_t i = 0; i < participants.size(); ++i) {
        if (participants[i].getId() == idParticipant) {
            // Suppression efficace
            participants.erase(participants.begin() + i);
            return true;
        }
    }
    return false;
}

void Evenement::afficherParticipants() const {
    if (participants.empty()) {
        cout << "   (Aucun participant inscrit)" << endl;
    } else {
        cout << "   === Liste des Inscrits (" << participants.size() << ") ===" << endl;
        for (const auto& p : participants) {
            p.afficherInfo();
        }
    }
}

void Evenement::afficherBase() const {
    cout << "ID: " << id << " | TITRE: " << titre << " (" << date << ")" << endl;
    if (salle) {
        cout << "   LIEU : " << salle->getNom() << " (" << salle->getEmplacement() << ")" << endl;
    } else {
        cout << "   LIEU : Non attribue" << endl;
    }
    cout << "   DUREE: " << duree << " min" << endl;
}

// IMPLÉMENTATION FILLE : CONFERENCE
Conference::Conference(const std::string& titre, const std::string& date, const int duree,const int maxParticipant, Salle* salle, 
                const std::string& orateur, const std::string& organisation)
    : Evenement(titre, date, duree, maxParticipant, salle), orateur(orateur), organisation(organisation) {}

Conference::Conference(const int id, const std::string& titre, const std::string& date, const int duree, const int maxParticipant, Salle* salle, 
                const std::string& orateur, const std::string& organisation)
    : Evenement(id, titre, date, duree, maxParticipant, salle), orateur(orateur), organisation(organisation) {}

string Conference::getOrateur() const { return orateur; }
string Conference::getOrganisation() const { return organisation; }

void Conference::setOrateur(const string& o) { orateur = o; }
void Conference::setOrganisation(const string& org) { organisation = org; }

void Conference::afficherDetails() const {
    cout << "\n[ CONFERENCE ] ";
    afficherBase();
    cout << "   ORATEUR : " << orateur << " (" << organisation << ")" << endl;
    cout << "NOMBRE TOTAL INSCRITS : " << participants.size() << endl;
}

// IMPLÉMENTATION FILLE : ATELIER
Atelier::Atelier(const std::string& titre,const std::string& date,const int duree, const int maxParticipant, Salle* salle, 
            const std::string& animateur,const std::string& niveau, const std::string& materielRequis)
    : Evenement(titre, date, duree, maxParticipant, salle), animateur(animateur), niveau(niveau), materielRequis(materielRequis) {}

Atelier::Atelier(const int id, const std::string& titre,const std::string& date,const int duree, const int maxParticipant, Salle* salle, 
            const std::string& animateur,const std::string& niveau, const std::string& materielRequis)
    : Evenement(id, titre, date, duree, maxParticipant, salle), animateur(animateur), niveau(niveau), materielRequis(materielRequis) {}

string Atelier::getAnimateur() const { return animateur; }
string Atelier::getNiveau() const { return niveau; }
string Atelier::getMateriel() const { return materielRequis; }

void Atelier::setAnimateur(const string& a) { animateur = a; }
void Atelier::setNiveau(const string& n) { niveau = n; }
void Atelier::setMateriel(const string& m) { materielRequis = m; }

void Atelier::afficherDetails() const {
    cout << "\n[ ATELIER ] ";
    afficherBase();
    cout << "   Animateur : " << animateur << endl;
    cout << "   NIVEAU : " << niveau << endl;
    cout << "   MATERIEL REQUIS : " << materielRequis << endl;
    cout << "   NOMBRE MAXIMAL DE PARTICIPANTS : " << maxParticipant << endl;
    cout << "NOMBRE TOTAL INSCRITS : " << participants.size() << endl;
}