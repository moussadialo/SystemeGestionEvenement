#include <iostream>
#include "menu.hpp"
#include "salle.hpp"
#include "utils.hpp"
#include "gestionSalle.hpp"
#include "gestionEvenement.hpp"   // A decommenter quand tu auras le fichier



// Ajoute ceci dans menu.cpp

// DANS MENU.CPP


int main() {
    introduction();
    // 1. Instanciation des gestionnaires (UNE SEULE FOIS)
    GestionSalle gs;
    GestionEvenement ge;  

    // 2. Chargement des donnees au demarrage
    gs.chargerDepuisFichier("salle.txt");
    ge.chargerDepuisFichier("evenement.txt", gs);

    int choix = 0;

    while (choix != 3) {

        menuPrincipal();

        choix = lireChoixMenu(3);
        switch (choix) {
            case 1: 
                gererAdmin(ge, gs); 
                break;
            case 2:  
                gererMenuParticipant(ge); 
                break;
            case 3:
                // Sauvegarde automatique en quittant
                gs.sauvegarderDansFichier("salle.txt");
                ge.sauvegarderDansFichier("evenement.txt");
                auRevoir();
                break;
            default:
                std::cout << "Choix invalide !" << std::endl;
                clearConsole();
                break;
        }
    }
    
    
    return 0;
}