#ifndef MENU_HPP
#define MENU_HPP

#include "gestionSalle.hpp" 
#include "gestionEvenement.hpp"
#include "evenement.hpp"

// ---- Menu principal ----
void menuPrincipal();

// ---- Mode Admin ----
void menuAdmin(); 
void gererAdmin(GestionEvenement& ge,GestionSalle& gs); 

// ---- Gestion Salle ----
void menuGestionSalle(); 
void gererGestionSalle(GestionSalle& gs); 

// ---- Gestion Evenement ----
void menuGestionEvenement();
void gererGestionEvenement(GestionEvenement& ge, GestionSalle& gs);

// ---- Gestion Inscription ----
void menuGestionInscription();
void gererGestionInscription(GestionEvenement& ge);

// ---- Mode Participant ----
void menuParticipant(); 
void gererMenuParticipant(GestionEvenement& ge);


#endif
