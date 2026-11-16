#ifndef SALLE_H
#define SALLE_H

#include <string>
#include "Sablier.h"

// Classe mere abstraite des trois salles du jeu.
class Salle
{
private:
    int numero;
    std::string nom;
    bool terminee;
    Sablier sablier;

protected:
    // Les classes filles appellent cette methode apres leurs verifications.
    void terminer();

public:
    Salle();
    Salle(int numero, const std::string& nom, int dureeSecondes);

    // Permet la destruction correcte d'une classe fille via un pointeur Salle.
    virtual ~Salle() = default;

    virtual void demarrer();
    void utiliserTempsParImages();
    void actualiserTemps(float dt);
    void retirerTemps(float secondes);
    virtual void afficherInformations() const;

    bool estTerminee() const;
    int getTempsRestant() const;
    bool tempsEcoule() const;

    int getNumero() const;
    const std::string& getNom() const;

    // Chaque salle doit definir ses propres conditions de reussite.
    virtual bool peutTerminer() const = 0;
};

#endif
