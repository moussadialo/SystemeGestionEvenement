#ifndef EVENEMENT_HPP
#define EVENEMENT_HPP

#include <string>
#include <vector>

// Inclusion des classe Salles et Participants
#include "salle.hpp"
#include "participant.hpp"

//======== Classe Mere =================
class Evenement {
    protected: // car les attributs doivent etre accessibles depuis les classe filles
        int id;
        static int compteurID; // pour l'auto-increment

        std::string titre;
        std::string date;
        int duree;
        int maxParticipant;
        Salle* salle; // Pointeur vers la salle

        // Chaque evenement possede sa propre liste de participant(relation de composition)
        // Sans evenement il n'y a pas de participants
        std::vector<Participant> participants;

    public:
        // Constructeur de creation (ID auto)
        Evenement(const std::string& titre, const std::string& date,const int duree,const int maxParticipant, Salle* salle);

        // Constructeur de chargement (ID impose)
        Evenement(const int id, const std::string& titre, const std::string& date, const int duree, const int maxParticipant, Salle* salle);

        virtual ~Evenement(); // Destructeur virtuel important !

        // --- GETTERS ---
        int getId() const;
        std::string getTitre() const;
        std::string getDate() const;
        int getDuree() const;
        int getMaxParticipant() const;
        Salle* getSalle() const;
        // Pour accéder à la liste (utile pour la sauvegarde)
        const std::vector<Participant>& getParticipants() const;
								
        // --- SETTERS ---
        static void setCompteurID(int dernierID);
        void setTitre(const std::string& titre);
        void setDate(const std::string& date);
        void setDuree(const int duree);
        void setMaxParticipant(int max);
        void setSalle(Salle* salle);

        // --- GESTION DES PARTICIPANTS  ---
        // Renvoie false si la salle est pleine
        bool ajouterParticipant(const Participant& p);
	
        // Renvoie false si participant non trouvé
        bool supprimerParticipant(int idParticipant);
        void afficherParticipants() const; 

        // --- METHODE VIRTUELLE PURE ---
        // Oblige Conference et Atelier à définir leur propre affichage
        virtual void afficherDetails() const = 0;

        // Petite aide pour afficher la partie commune (titre, date...)
        void afficherBase() const;
};

//======== Classes Filles =================
class Conference : public Evenement {
    private:
        std::string orateur;
        std::string organisation;

    public:
        // Constructeur Création
        Conference(const std::string& titre, const std::string& date, const int duree,const int maxParticipant, Salle* salle, 
                const std::string& orateur, const std::string& organisation);
        
        // Constructeur Chargement
        Conference(const int id, const std::string& titre, const std::string& date, const int duree,const int maxParticipant, Salle* salle, 
                const std::string& orateur, const std::string& organisation);

        // Getters spécifiques
        std::string getOrateur() const;
        std::string getOrganisation() const;
        // Setteurs spécifiques
        void setOrateur(const std::string& orateur);
        void setOrganisation(const std::string& organisation);

        // Surcharge
        void afficherDetails() const override;
};

class Atelier : public Evenement {
    private:
        std::string animateur;
        std::string niveau;   // ex: "Débutant"
        std::string materielRequis; // ex: "PC Portable"

    public:
        // Constructeur Création
        Atelier(const std::string& titre,const std::string& date,const int duree, const int maxParticipant, Salle* salle, 
                const std::string& animateur,const std::string& niveau, const std::string& materiel);
                
        // Constructeur Chargement
        Atelier(const int id, const std::string& titre,const std::string& date,const int duree, const int maxParticipant, Salle* salle, 
                const std::string& animateur, const std::string& niveau, const std::string& materielRequis);

        // Getters spécifiques
        std::string getAnimateur() const;
        std::string getNiveau() const;
        std::string getMateriel() const;
        // Setteurs Specifiques
        void setAnimateur(const std::string& animateur);
        void setNiveau(const std::string& niveau);
        void setMateriel(const std::string& materiel);  
        // Surcharge
        void afficherDetails() const override;
};

#endif