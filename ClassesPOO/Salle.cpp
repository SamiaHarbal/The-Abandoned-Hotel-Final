#include "Salle.h"
#include <iostream>

Salle::Salle()
    : numero(0), nom("Salle sans nom"), terminee(false), sablier(300)
{
}

Salle::Salle(int numero, const std::string& nom, int dureeSecondes)
    : numero(numero), nom(nom), terminee(false), sablier(dureeSecondes)
{
}

void Salle::demarrer()
{
    // Le sablier ignore les appels suivants sans remettre le temps a zero.
    sablier.demarrer();
}

void Salle::afficherInformations() const
{
    std::cout << "Salle " << numero << " : " << nom << '\n';
    std::cout << "Etat : " << (terminee ? "Terminee" : "Non terminee") << '\n';
    sablier.afficherTempsRestant();
}

bool Salle::estTerminee() const
{
    return terminee;
}

int Salle::getTempsRestant() const
{
    return sablier.getTempsRestant();
}

bool Salle::tempsEcoule() const
{
    return sablier.estEcoule();
}

int Salle::getNumero() const
{
    return numero;
}

const std::string& Salle::getNom() const
{
    return nom;
}

void Salle::terminer()
{
    // L'expiration du temps ne termine pas automatiquement une salle.
    terminee = true;
}

void Salle::utiliserTempsParImages() { sablier.utiliserTempsParImages(); }
void Salle::actualiserTemps(float dt) { sablier.actualiser(dt); }
void Salle::retirerTemps(float secondes) { sablier.retirerTemps(secondes); }
