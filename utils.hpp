#ifndef UTILS_HPP
#define UTILS_HPP
#include <string>

void clearConsole();
void titre(std::string t);
void pause();

void introduction();
void auRevoir();

// Validation Date et Email
bool estEmailValide(const std::string& email);
bool estDateValide(const std::string& date);

// --- LECTURE SECURISEE (boucle tant que c'est faux) ---
std::string lireEmail(const std::string& message);
std::string lireDate(const std::string& message);
int lireEntier(const std::string& message);
int lireChoixMenu(int max);


#endif