#include "Sablier.h"
#include <iostream>
#include <algorithm>
#include <cmath>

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
        instantDepart = chrono::steady_clock::now();
        demarre = true;
    }
}

int Sablier::getTempsRestant() const
{
    if (tempsParImages)
        return static_cast<int>(ceil(max(0.0f, dureeSecondes - secondesEcoulees)));
    if (!demarre)
    {
        return dureeSecondes;
    }

    const auto secondesEcoulees = chrono::duration_cast<chrono::seconds>(
        chrono::steady_clock::now() - instantDepart).count();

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
    secondesEcoulees = 0.0f;
    demarre = false;
    instantDepart = chrono::steady_clock::time_point();
}

void Sablier::afficherTempsRestant() const
{
    cout << "Temps restant : " << getTempsRestant() << " s\n";
}

void Sablier::utiliserTempsParImages() { tempsParImages = true; }
void Sablier::actualiser(float dt) {
    if (demarre && tempsParImages)
        secondesEcoulees = min(static_cast<float>(dureeSecondes),
                                   secondesEcoulees + max(0.0f, dt));
}
void Sablier::retirerTemps(float secondes) {
    if (tempsParImages) actualiser(secondes);
    else instantDepart -= chrono::duration_cast<chrono::steady_clock::duration>(
        chrono::duration<float>(max(0.0f, secondes)));
}
