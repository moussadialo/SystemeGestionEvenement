#include "gestionEvenement.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

using namespace std;

// --- DESTRUCTEUR ---
GestionEvenement::~GestionEvenement() {
    // On doit supprimer manuellement les objets créés avec 'new'
    for (auto evt : listeEvenements) {
        delete evt;
    }
    listeEvenements.clear();
}

// nombre d evenement
int GestionEvenement::getNombreEvenement() const { return listeEvenements.size();}

// --- AJOUT ---
void GestionEvenement::ajouterEvenement(Evenement* evt) {
    if (evt != nullptr) {
        listeEvenements.push_back(evt);
        cout << ">> Evenement ajoute avec succes !" << endl;
    }
}

// --- LISTER ---
void GestionEvenement::listerEvenements() const {
    if (listeEvenements.empty()) {
        cout << "Aucun evenement enregistre." << endl;
        return ;
    }
    
    for (const auto& evt : listeEvenements) {
        evt->afficherDetails(); // Appel polymorphique (affiche Conf ou Atelier)
        cout << "----------------------------------------" << endl;
    }
} 

// --- Rechercher un evenement existant ---
Evenement* GestionEvenement::rechercherEvenement(int id) {
    for (auto evt : listeEvenements) {
        if (evt->getId() == id) {
            return evt;
        }
    }
    return nullptr;
}
// Modifier les info d'un evenement
void GestionEvenement::modifierEvenement(int id) {
    Evenement* evt = rechercherEvenement(id);
    if (!evt) return; // Message d'erreur déjà géré par rechercherEvenement

    cout << "--- Modification de : " << evt->getTitre() << " ---" << endl;
    
    string input;
    cout << "Nouveau titre (Entree pour ne pas changer) : ";
    getline(cin, input);
    if(!input.empty()) evt->setTitre(input);

    cout << "Nouvelle date (Entree pour ne pas changer) : ";
    getline(cin, input);
    if(!input.empty()) evt->setDate(input);

    // Note: Pour modifier la durée ou le maxParticipant (int), c'est plus complexe
    // car getline lit des strings. Pour faire simple ici :
    cout << ">> Modification terminee." << endl;
}

// --- SUPPRIMER ---
bool GestionEvenement::supprimerEvenement(int id) {

    for (size_t i = 0; i < listeEvenements.size(); ++i) {
        if (listeEvenements[i]->getId() == id) {
            delete listeEvenements[i]; // On libère la mémoire !
            listeEvenements.erase(listeEvenements.begin() + i); // On retire du vecteur
            cout << ">> Evenement supprime." << endl;
            return true;
        }
    }
    return false;
}

// ==========================================
//           GESTION DES FICHIERS
// ==========================================

bool GestionEvenement::sauvegarderDansFichier(const string& nomFichier) const {
    ofstream fichier(nomFichier);
    if (!fichier) {
        cout << "Erreur d'ouverture du fichier en ecriture." << endl;
        return false;
    }

    for (const auto& evt : listeEvenements) {
        // 1. Identification du type via dynamic_cast
        if (auto* conf = dynamic_cast<Conference*>(evt)) {
            fichier << "CONF;"; // Marqueur pour dire "C'est une conf"
        } else if (auto* atelier = dynamic_cast<Atelier*>(evt)) {
            fichier << "ATEL;"; // Marqueur pour dire "C'est un atelier"
        }

        // 2. Ecriture des attributs communs
        // Format : ID;Titre;Date;Duree;IdSalle
        fichier << evt->getId() << ";"
                << evt->getTitre() << ";"
                << evt->getDate() << ";"
                << evt->getDuree() << ";";

        // Gestion de la salle (si nullptr, on met -1)
        if (evt->getSalle()) 
            fichier << evt->getSalle()->getId() << ";";
        else 
            fichier << "-1;";

        // 3. Ecriture des attributs specifiques
        if (auto* conf = dynamic_cast<Conference*>(evt)) {
            fichier << conf->getOrateur() << ";"
                    << conf->getOrganisation() << ";";
        } else if (auto* atelier = dynamic_cast<Atelier*>(evt)) {
            fichier << atelier->getAnimateur() << ";"
                    << atelier->getNiveau() << ";"
                    << atelier->getMateriel() << ";"
                    << atelier->getMaxParticipant() << ";";
        }

        // 4. IMPORTANT : Nombre de participants inscrits
        // Cela permet de savoir combien de lignes lire ensuite
        fichier << evt->getParticipants().size() << endl;

        // 5. Boucle pour sauvegarder les participants JUSTE EN DESSOUS
        for (const auto& p : evt->getParticipants()) {
            fichier << p.getId() << ";"
                    << p.getNomComplet() << ";"
                    << p.getEmail() << ";"
                    << p.getAge() << ";"
                    << p.getStatut() << endl;
        }
    }
    return true;
}

bool GestionEvenement::chargerDepuisFichier(const string& nomFichier, GestionSalle& gs) {
    ifstream fichier(nomFichier);
    if (!fichier) {
        cout << "Fichier evenement introuvable (creation au prochain ajout)." << endl;
        return false;
    }

    // On vide la liste actuelle proprement
    for (auto e : listeEvenements) delete e;
    listeEvenements.clear();
    int maxId = 0;
    string ligne;
    // On lit le fichier ligne par ligne
    while (getline(fichier, ligne)) {
        stringstream ss(ligne);
        string segment;
        
        // --- 1. Lecture du type d'événement ---
        string type;
        getline(ss, type, ';'); // "CONF" ou "ATEL"
        // Variables pour stocker les données lues
        int id, idSalle, duree,maxParticipants, nbParticipants;
        string titre, date;
       
        // Lecture des champs communs
        getline(ss, segment, ';'); id = stoi(segment);
        maxId = max(maxId, id); 
        getline(ss, titre, ';');
        getline(ss, date, ';');
        getline(ss, segment, ';'); duree = stoi(segment);
        
        getline(ss, segment, ';'); idSalle = stoi(segment);

        // Recherche de la vraie salle via GestionSalle
        Salle* salle = nullptr;
        if (idSalle != -1) {
            salle = gs.rechercherSalle(idSalle);
        }

        Evenement* nouvelEvent = nullptr;

        // --- 2. Création de l'objet selon le type ---
        if (type == "CONF") {
            string orateur, organisation;
            getline(ss, orateur, ';');
            getline(ss, organisation, ';');
            
            // On lit le nombre de participants à la fin de la ligne CONF
            getline(ss, segment, ';'); nbParticipants = stoi(segment);

            nouvelEvent = new Conference(id, titre, date, duree, maxParticipants, salle, orateur, organisation);

        } else if (type == "ATEL") {
            string animateur, niveau, materiel;
            getline(ss, animateur, ';');
            getline(ss, niveau, ';');
            getline(ss, materiel, ';');
            getline(ss,segment,';'); maxParticipants = stoi(segment);
            
            // On lit le nombre de participants à la fin de la ligne ATEL
            getline(ss, segment, ';'); nbParticipants = stoi(segment);

            nouvelEvent = new Atelier(id, titre, date, duree, maxParticipants, salle, animateur, niveau, materiel);
        }

        // --- 3. Lecture des Participants Imbriqués ---
        if (nouvelEvent != nullptr) {
            for (int i = 0; i < nbParticipants; ++i) {
                string lignePart;
                if (getline(fichier, lignePart)) { // Lit la ligne suivante
                    stringstream ssPart(lignePart);
                    string tmp, nom, email, statut;
                    int idPart, age;

                    getline(ssPart, tmp, ';'); idPart = stoi(tmp);
                    getline(ssPart, nom, ';');
                    getline(ssPart, email, ';');
                    getline(ssPart, tmp, ';'); age = stoi(tmp);
                    getline(ssPart, statut, ';');

                    // On reconstruit le participant
                    Participant p(idPart, nom, email, age, statut);
                    
                    // On l'ajoute directement à l'événement 
                    // mais 'ajouterParticipant' fera l'affaire ici.
                    nouvelEvent->ajouterParticipant(p);
                }
            }
            // On ajoute l'événement complet à la liste
            listeEvenements.push_back(nouvelEvent);
            
            // Mise à jour du compteur ID pour éviter les doublons futurs
            Evenement::setCompteurID(maxId); 
        }
    }
    return true;
}

// ==========================================
//           Gestion Inscription
// ==========================================

bool GestionEvenement::inscrireParticipant(int idEvent, const Participant& p) {
    Evenement* evt = rechercherEvenement(idEvent);
    if (evt) {
        // La méthode de la classe Evenement gère les doublons et la capacité
        evt->ajouterParticipant(p);
        return true;
    }
    return false;
}

void GestionEvenement::desinscrireParticipant(int idEvent, int idParticipant) {
    Evenement* evt = rechercherEvenement(idEvent);
    if (evt) {
        if (evt->supprimerParticipant(idParticipant)) {
            cout << ">> Participant supprime." << endl;
        } else {
            cout << ">> Participant introuvable dans cet evenement." << endl;
        }
    }
}

void GestionEvenement::listerParticipantsEvenement(int idEvent) {
    Evenement* evt = rechercherEvenement(idEvent);
    if (evt) {
        
        evt->afficherParticipants();
    }
}

void GestionEvenement::listeTrieeParticipantsEvenement(int idEvent) {
    Evenement* evt = rechercherEvenement(idEvent);
    if (evt) {
        // On copie la liste pour pouvoir la trier sans modifier l'originale
        vector<Participant> listeTriee = evt->getParticipants();
        
        // UTILISATION DE LA STL (nécessite operator<)
        sort(listeTriee.begin(), listeTriee.end());

        cout << "\n--- Participants (Tries par nom) ---" << endl;
        for (const auto& p : listeTriee) {
            // UTILISATION DE L'OPERATEUR <<
            cout << p << endl; 
        }
    }
}