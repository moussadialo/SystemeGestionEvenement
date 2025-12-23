#include "utils.hpp"
#include <iostream>
#include <limits> // Pour numeric_limits
#include <cstdlib> // Pour system()
#include <regex>
using namespace std;


// Nettoyer la console
void clearConsole() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
// Attends que l'utilisateur tape une touche pour continuer
void pause() {
#ifdef _WIN32
    // Code spécifique pour Windows
    // Affiche automatiquement "Appuyez sur une touche pour continuer..."
    system("pause"); 
#else
    // Code pour Linux / Mac / Autres
    cout << "\nAppuyez sur Entree pour continuer...";
    cin.get(); 
#endif
}

// ====Animation====

void titre(string t) {
    cout << "\n========================================" << endl;
    cout << "      " << t << endl;
    cout << "========================================" << endl;
}

void introduction() {
    clearConsole();
    cout << "\n\n";
    cout << "  ***********************************************************" << endl;
    cout << "  * *" << endl;
    cout << "  * E V E N T    M A N A G E R    S Y S T E M       *" << endl;
    cout << "  * *" << endl;
    cout << "  ***********************************************************" << endl;
    cout << "\n";
    cout << "     >> Initialisation du systeme..." << endl;
    cout << "     >> Chargement de la base de donnees... [OK]" << endl;
    cout << "\n";
    
    pause(); 
    clearConsole();
}

void auRevoir() {
    clearConsole();
    cout << "\n\n";
    cout << "  ===========================================================" << endl;
    cout << "                  FERMETURE DU SYSTEME                       " << endl;
    cout << "  ===========================================================" << endl;
    cout << "\n";
    cout << "     >> Sauvegarde des donnees... [OK]" << endl;
    cout << "     >> Deconnexion reussie." << endl;
    
    #ifdef _WIN32
    system("timeout /t 3 >nul"); 
    #else
    cin.get();
    #endif
}

// --- SÉCURITÉ DES ENTRÉES ---

int lireEntier(const string& message) {
    int valeur;
    while (true) {
        cout << message;
        if (cin >> valeur) {
            // Si l'entrée est un nombre valide
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // On vide le buffer
            return valeur;
        } else {
            // Si l'utilisateur a tapé des lettres
            cout << ">> Erreur : Veuillez entrer un nombre entier valide !" << endl;
            cin.clear(); // On répare le canal d'entrée
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // On vide le buffer
        }
    }
}

int lireChoixMenu(int max) { 
    int choix;
    while (true) {
        cout << "Votre choix ( 1"  << "-" << max << ") : ";
        if (cin >> choix) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choix >= 1 && choix <= max) {
                return choix;
            } else {
                cout << ">> Erreur : Choix hors limite." << endl;
            }
        } else { 
            cout << ">> Erreur : Ce n'est pas un nombre." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

bool estEmailValide(const string& email) {
    // Regex simple pour email : 
    // Des caractères + @ + Des caractères + . + 2 à 4 lettres
    const regex pattern("(\\w+)(\\.|_)?(\\w*)@(\\w+)(\\.(\\w+))+");
    return regex_match(email, pattern);
}

bool estDateValide(const string& date) {
    // 1. Vérif du format JJ/MM/AAAA via Regex
    // \d{2} veut dire "2 chiffres"
    const regex pattern("\\d{2}/\\d{2}/\\d{4}");
    
    if (!regex_match(date, pattern)) return false;

    // 2. Vérif logique (Pas de mois 13 ou jour 32)
    int jour = stoi(date.substr(0, 2));
    int mois = stoi(date.substr(3, 2));
    int annee = stoi(date.substr(6, 4));

    if (annee < 2025 || annee > 2100) return false;
    if (mois < 1 || mois > 12) return false;

    // Nombre de jours par mois
    int joursDansMois[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    
    // Gestion année bissextile pour Février (divisible par 4)
    if ((annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0)) {
        joursDansMois[2] = 29;
    }

    if (jour < 1 || jour > joursDansMois[mois]) return false;

    return true;
}

// ==========================================
//           LECTURE BLINDEE
// ==========================================

string lireEmail(const string& message) {
    string email;
    while (true) {
        cout << message;
        getline(cin, email);
        
        if (estEmailValide(email)) {
            return email;
        } else {
            cout << ">> Erreur : Format d'email invalide (ex: nom@domaine.com)" << endl;
        }
    }
}

string lireDate(const string& message) {
    string date;
    while (true) {
        cout << message;
        getline(cin, date);
        
        if (estDateValide(date)) {
            return date;
        } else {
            cout << ">> Erreur : Date invalide (Format attendu : JJ/MM/AAAA)" << endl;
        }
    }
}