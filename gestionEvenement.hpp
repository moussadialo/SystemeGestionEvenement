#ifndef GESTION_EVENEMENT_HPP
#define GESTION_EVENEMENT_HPP

#include <vector>
#include <string>

#include "evenement.hpp"
#include "gestionSalle.hpp" 

class GestionEvenement { 
    private:
        //Vecteurs de Pointeurs pour stocker les evenements
        std::vector<Evenement*> listeEvenements;
    public:

        //Recuperer le nombre d'evenement
        int getNombreEvenement() const;

        //Destructeur (pour nettoyer la memoire)
        ~GestionEvenement();

        //Ajouter un evenement(allouer avec new)
        void ajouterEvenement(Evenement* evt);

        // Supprime un événement par son ID
        bool supprimerEvenement(int id);
        
        // Affiche la liste complète des evenements
        void listerEvenements() const;

        // Trouve un événement par son ID
        Evenement* rechercherEvenement(int id);

         // Modifier un événement par son ID
        void modifierEvenement(int id);

        // --- GESTION FICHIERS ---
        // Sauvegarde tout (Events + Participants)
        bool sauvegarderDansFichier(const std::string& nomFichier) const;
        
        // Charge tout. A besoin de GestionSalle pour transformer 
        // les ID de salle en objets Salle*
        bool chargerDepuisFichier(const std::string& nomFichier, GestionSalle& gs);

        // --- Gestion PARTICIPANTS ---
        // Ces méthodes simplifient la vie dans le menu :
        // Elles trouvent l'événement et appellent ses méthodes internes.
        bool inscrireParticipant(int idEvent, const Participant& p);
        void desinscrireParticipant(int idEvent, int idParticipant);
        void listerParticipantsEvenement(int idEvent);
        void listeTrieeParticipantsEvenement(int idEvent);
};
#endif