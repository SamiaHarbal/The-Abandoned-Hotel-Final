#ifndef SABLIER_H
#define SABLIER_H

#include <chrono>

class Sablier
{
private:
    int dureeSecondes;
    bool tempsParImages = false;
    float secondesEcoulees = 0.0f;
    bool demarre;
    std::chrono::steady_clock::time_point instantDepart;

public:
    // Une duree negative est remplacee par zero.
    explicit Sablier(int dureeInitialeSecondes);

    // Un second appel ne recommence pas le compte a rebours.
    void demarrer();
    void utiliserTempsParImages();
    void actualiser(float dt);
    void retirerTemps(float secondes);
    int getTempsRestant() const;
    bool estEcoule() const;
    bool estDemarre() const;

    // Retrouve la duree initiale et attend un nouveau demarrage.
    void reinitialiser();
    void afficherTempsRestant() const;
};

#endif
