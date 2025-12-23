#include <iostream>
#include "menu.hpp"
#include "utils.hpp"
#include <string>



void menuPrincipal() {
    titre("MENU PRINCIPAL");
    std::cout << "1. Administrateur" << std::endl;
    std::cout << "2. Inscription" << std::endl;
    std::cout << "3. Quitter" << std::endl;
}

void menuAdmin() {
    titre("ADMINISTRATEUR");
    std::cout << "1. Gestion des Salles" << std::endl;
    std::cout << "2. Gestion des Evenements" << std::endl;
    std::cout << "3. Gestion des Inscriptions" << std::endl;
    std::cout << "4. Retour au menu principal" << std::endl;
}

void gererAdmin(GestionEvenement& ge,GestionSalle& gs) {
    int choix = 0;
    while(choix != 4) {
        clearConsole();
        menuAdmin();

        choix = lireChoixMenu(4);
        switch (choix) {
            case 1: gererGestionSalle(gs); break; // On transmet gs
            case 2: gererGestionEvenement(ge, gs); break;
            case 3: gererGestionInscription(ge); break;
            case 4: 
                clearConsole(); 
                break;
            default: 
                std::cout << "Option invalide"; 
                pause();
                break;
        }
    }
}


void menuGestionEvenement() {
    titre("GESTION DES EVENEMENTS");
    std::cout << "1. Ajouter un evenement" << std::endl;
    std::cout << "2. Modifier un evenement" << std::endl;
    std::cout << "3. Supprimer un evenement" << std::endl;
    std::cout << "4. Lister tous les evements" << std::endl;
    std::cout << "5. Retour" << std::endl;
}

void gererGestionEvenement(GestionEvenement& ge, GestionSalle& gs) {

    int choix = 0;
    while(choix !=5) {
        clearConsole();
        menuGestionEvenement();
        
        choix = lireChoixMenu(5);
        switch (choix)
        {
            case 1: {
                clearConsole();
                std::string titreEvent, date; int duree; int idSalle, maxParticipant = 10000;
                int choixType = 0;
                titre("CREATION EVENEMENT\nINFORMATIONS DE L'EVENEMENT");
                std::cout << "Type de l'evenement " << std::endl;
                std::cout << "1. Conference\n2.Atelier" << std::endl;
                choixType = lireChoixMenu(2);  
                std::cout << "Titre : "; getline(std::cin, titreEvent);
                date = lireDate("Date (JJ/MM/AAAA) : ");
                duree = lireEntier("Duree (minutes) : ");

                // choix de la salle
                std::cout << "\nCHOIX DE LA SALLE";
                gs.listerSalles();
                idSalle = lireEntier("ID de la salle (0 pour aucune) : ");
                Salle* maSalle = nullptr;
                if (idSalle != 0) {
                    maSalle = gs.rechercherSalle(idSalle);
                    maxParticipant = maSalle->getCapacite();
                }
                // On instancie le nouvel Evenement
                Evenement* nouvelEvenement = nullptr; // Pointeur generique vide
                
                // On demande les attributs specifique suivant le type d'evenement choisi
                if(choixType == 1) { // C'est une Conference
                    std::string orateur, organisation;
                    std::cout << "Orateur : "; getline(std::cin, orateur);
                    std::cout << "Organisation : "; getline(std::cin, organisation);

                    // Creation d'une conference stocker dans le pointeur Evenement
                    nouvelEvenement = new Conference(titreEvent, date, duree, maxParticipant, maSalle, orateur, organisation);

                } else if(choixType == 2) {
                    std::string animateur, niveau, materielRequis;
                    std::cout << "Animateur : "; getline(std::cin, animateur);
                    std::cout << "niveau de l'atelier : "; getline(std::cin, niveau);
                    std::cout << "Materiel Requis : "; getline(std::cin, materielRequis);
                    maxParticipant = lireEntier("Nombre de participants : ");

                    // Creation d'un atelier stocker dans le pointeur Evenement
                    nouvelEvenement = new Atelier(titreEvent, date, duree, maxParticipant, maSalle, animateur, niveau, materielRequis);
                }
                
                if(nouvelEvenement != nullptr) {
                    ge.ajouterEvenement(nouvelEvenement);
                    //Sauvegarde directe pour ne rien perdre
                    ge.sauvegarderDansFichier("evenement.txt");
                }
            
                pause();
                break;
            }

            case 2:
                clearConsole();
                titre("MODIFICATION D'UN EVENEMENT");
                std::cout << "Modification d'un evenement a implementer plus tard\n";
                pause();
                break;
            case 3: {
                clearConsole();
                titre("SUPPRESSION D'UN EVENEMENT");
                int idEvent;
                idEvent = lireEntier("ID de l'evenement a supprimer : ");

                if(ge.supprimerEvenement(idEvent)) {
                    ge.sauvegarderDansFichier("evenement.txt");
                } else {
                    std::cout << "Impossible de supprimer un evenement qui n'existe pas" << std::endl;
                }
                pause();
                break;
            }  
            case 4:
                clearConsole();
                titre("LISTE DES EVENEMENTS");
                ge.listerEvenements();
                pause();
                break;
            case 5:
                break;
            default:
                std::cout << "Option invalide"; 
                pause();
                break;
        }
    }
}
 
void menuGestionSalle() {
    titre("GESTION DES SALLES");
    std::cout << "1. Ajouter une salle" << std::endl;
    std::cout << "2. Lister toutes les salles" << std::endl;
    std::cout << "3. Retour" << std::endl;
}

void gererGestionSalle(GestionSalle& gs) {
    int choix = 0;
    std::string nom, emplacement; 
    int capacite;

    while(choix != 3) {
        clearConsole();
        menuGestionSalle();

        choix = lireChoixMenu(3);
        switch (choix) {
        case 1: 
            clearConsole();
            titre("INSERTION DE SALLES");
            std::cout << "Nom de la salle : ";
            getline(std::cin, nom);
            std::cout << "Emplacement de la salle : ";
            getline(std::cin, emplacement);
            capacite = lireEntier("Capacite de la salle : ");

            gs.ajouterSalle(nom, emplacement, capacite);
            gs.sauvegarderDansFichier("salle.txt");
            pause();
            break;
        case 2: 
            clearConsole();
            titre("LISTE DES SALLES");
            gs.listerSalles(); 
            pause();
            break;
        case 3: 
            break;
        default: 
            std::cout << "Option invalide"; 
            pause();
            break;
        }
    }
}

void menuGestionInscription() {
    titre("GESTION DES INSCRIPTIONS"); 
    std::cout << "1. Voir les inscrits d'un evenement" << std::endl;  
    std::cout << "2. Inscrire un participant a un evenement" << std::endl; 
    std::cout << "3. Desinscrire un participant d'un evenement" << std::endl; 
    std::cout << "4. Retour" << std::endl;
}

void gererGestionInscription(GestionEvenement& ge) {
    int choix = 0;
    while(choix != 4) {
        clearConsole();
        menuGestionInscription();

        choix = lireChoixMenu(4);
        switch (choix) {
            case 1:{ // Voir inscrits
                clearConsole();
                ge.listerEvenements();  
                if(ge.getNombreEvenement() != 0) {
                    int idEvent;
                    idEvent = lireEntier("\n[?] ID de l'evenement : ");
                    if(ge.rechercherEvenement(idEvent) == nullptr) {
                        std::cout << "L'evenement avec ID : " << idEvent << "n'existe pas";
                        break;
                    }
                    ge.listerParticipantsEvenement(idEvent);
                }
                pause(); // On laisse le temps de lire
                break;
            }
            case 2: { // Inscrire
                clearConsole();
                titre("NOUVELLE INSCRIPTION");
                ge.listerEvenements();
                int idEvent;
                idEvent = lireEntier("\n[?] ID de l'evenement : ");
                
                if(ge.rechercherEvenement(idEvent) == nullptr) {
                    std::cout << ">> Erreur : Evenement introuvable !" << std::endl;
                    pause();
                    break;
                }
                
                std::string nom, email, statut; int age;
                std::cout << "Nom complet : "; getline(std::cin, nom);
                email = lireEmail("Adresse Email : ");
                age = lireEntier("Age : ");
                std::cout << "Statut(Etudiant/VIP/Autre) : "; getline(std::cin, statut);

                Participant p(nom, email, age, statut);

                if(ge.inscrireParticipant(idEvent, p)) {
                    std::cout << "\n[V] Succes ! " << nom << " a bien ete ajoute." << std::endl;
                    // Sauvegarde auto
                    ge.sauvegarderDansFichier("evenement.txt");
                }
                pause();
                break; 
            }
            case 3: {
                clearConsole();
                int idEvent, idParticipant;
                titre("DESINSCRIPTION");
                idEvent = lireEntier("[?] ID de l'evenement : ");
                if(ge.rechercherEvenement(idEvent) == nullptr) {
                    std::cout << ">> Erreur : Evenement introuvable !" << std::endl;
                    pause();
                    break;
                }
                idParticipant = lireEntier("[?] ID du participant a retirer : ");
                ge.desinscrireParticipant(idEvent, idParticipant);
                ge.sauvegarderDansFichier("evenement.txt");
                pause();
                break;
            }
            case 4: break;
            default: 
                std::cout << "Choix invalide" << std::endl;
                pause();
                break;
        }
    }
}

void menuParticipant() {
    titre("INSCRIPTION");
    std::cout << "1. Voir tous les evenements" << std::endl;
    std::cout << "2. S'inscrire a un evenement" << std::endl;
    std::cout << "3. Se desinscrire a un evenement" << std::endl;
    std::cout << "4. Retour au menu principal" << std::endl;
}

void gererMenuParticipant(GestionEvenement& ge) { 
    int choix = 0;
    while(choix != 4) {
        clearConsole();
        menuParticipant();

        choix = lireChoixMenu(4);
        switch (choix) {
            case 1: // Voir inscrits
                clearConsole();
                titre("LISTE DES EVENEMENTS");
                ge.listerEvenements();
                pause();
                break;
            case 2: { // Inscrire
                clearConsole();
                ge.listerEvenements();
                int idEvent;
                titre("NOUVELLE INSCRIPTION");
                idEvent = lireEntier("[?] ID de l'evenement : ");
                if(ge.rechercherEvenement(idEvent) == nullptr) {
                    std::cout << ">> Erreur : Evenement introuvable !" << std::endl;
                    pause();
                    break;
                }
                std::string nom, email, statut; int age;
                std::cout << "Nom : "; getline(std::cin, nom);
                std::cout << "Email : "; getline(std::cin, email);
                age = lireEntier("Age : ");
                std::cout << "Statut : "; getline(std::cin, statut);

                Participant p(nom, email, age, statut);
                if(ge.inscrireParticipant(idEvent, p)) {
                    std::cout << "Inscription reussie. "
                    << "Votre identifiant est " << p.getId()
                    << " Conserver bien cet identifiant...\n";
                    // Sauvegarde auto
                    ge.sauvegarderDansFichier("evenement.txt");
                }
                pause();
                break;
            }
            case 3: {
                clearConsole();
                int idEvent, idParticipant;
                titre("DESINSCRIPTION");
                idEvent = lireEntier("[?] ID de l'evenement : ");
                if(ge.rechercherEvenement(idEvent) == nullptr) {
                    std::cout << ">> Erreur : Evenement introuvable !" << std::endl;
                    pause();
                    break;
                }
                idParticipant = lireEntier("[?] Votre Id : ");
                ge.desinscrireParticipant(idEvent, idParticipant);
                ge.sauvegarderDansFichier("evenement.txt");
                pause();
                break;
            }
            
            case 4: 
                clearConsole(); 
                break;
            default: 
                std::cout << "Choix invalide" << std::endl;
                pause();
                break;
        }
    }
}
