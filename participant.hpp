#ifndef PARTICIPANT_HPP
#define PARTICIPANT_HPP

#include <string>

class Participant {
private:
    int id;                 // ID unique de l'objet
    static int compteurID;    // Compteur pour l'auto-incrémentation
    
    std::string nomComplet;
    std::string email;
    int age;
    std::string statut;     // Ex: "Etudiant", "VIP", "Interne"

public:
    // Constructeur sans id
    Participant(const std::string& nomComplet, 
                const std::string& email, 
                const int age,
                const std::string& statut
            );
    // Constructeur avec id
    Participant(const int id,
                const std::string& nomComplet, 
                const std::string& email, 
                const int age,
                const std::string& statut
            );

    // --- GETTERS ---
    int getId() const;
    std::string getNomComplet() const;
    std::string getEmail() const;
    std::string getStatut() const;
    int getAge() const;

    // --- SETTERS ---
    void setNomComplet(const std::string& nom);
    void setEmail(const std::string& email);
    void setStatut(const std::string& statut);
    void setAge(const int age);
    static void setCompteurID(const int dernierID);

    // --- AFFICHAGE ---
    void afficherInfo() const;
    
    //comparer deux participants
    bool operator==(const Participant& autre) const; // Pour l'égalité
    bool operator<(const Participant& other) const; // Pour le tri
    friend std::ostream& operator<<(std::ostream& os, const Participant& p); // Pour l'affichage
};

#endif