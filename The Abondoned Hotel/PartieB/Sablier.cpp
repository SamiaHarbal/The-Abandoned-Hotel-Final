#include "Sablier.h"
#include <iostream>

Sablier::Sablier(int dureeInitialeSecondes)
    : dureeSecondes(dureeInitialeSecondes), demarre(false), instantDepart()
{
    if (dureeSecondes < 0)
    {
        dureeSecondes = 0;
    }
}

void Sablier::demarrer()
{
    if (!demarre)
    {
        instantDepart = std::chrono::steady_clock::now();
        demarre = true;
    }
}

int Sablier::getTempsRestant() const
{
    if (!demarre)
    {
        return dureeSecondes;
    }

    // On compte uniquement les secondes entieres deja ecoulees.
    const auto secondesEcoulees = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::steady_clock::now() - instantDepart).count();

    if (secondesEcoulees >= dureeSecondes)
    {
        return 0;
    }

    return dureeSecondes - static_cast<int>(secondesEcoulees);
}

bool Sablier::estEcoule() const
{
    return getTempsRestant() == 0;
}

bool Sablier::estDemarre() const
{
    return demarre;
}

void Sablier::reinitialiser()
{
    demarre = false;
    instantDepart = std::chrono::steady_clock::time_point();
}

void Sablier::afficherTempsRestant() const
{
    std::cout << "Temps restant : " << getTempsRestant() << " s\n";
}
