#include "Bombe.h"
#include<iostream>
Bombe::Bombe()
    : nombreReponsesNecessaires(3), nombreBonnesReponses(0),
      defiCommence(false), defiPerdu(false)
{
}

Bombe::Bombe(int nombreReponsesNecessaires)
    : nombreReponsesNecessaires(nombreReponsesNecessaires),
      nombreBonnesReponses(0), defiCommence(false), defiPerdu(false)
{
    if (this->nombreReponsesNecessaires < 1)
    {
        this->nombreReponsesNecessaires = 1;
    }
}

void Bombe::commencerDefi()
{
    // Ne remet pas la progression a zero lors d'un nouvel appel.
    defiCommence = true;
}

bool Bombe::enregistrerBonneReponse()
{
    if (!defiCommence || defiPerdu || estDesamorcee())
    {
        return false;
    }

    // Salle3 doit compter une seule fois chaque question reussie.
    nombreBonnesReponses++;
    return true;
}

void Bombe::gererMauvaiseReponse()
{

    // Une mauvaise reponse n'ajoute aucune penalite.
    // La progression est conservee et le joueur peut reessayer.
}

bool Bombe::estDesamorcee() const
{
    return defiCommence && !defiPerdu
        && nombreBonnesReponses >= nombreReponsesNecessaires;
}

bool Bombe::estPerdue() const
{
    return defiPerdu;
}

void Bombe::signalerTempsEcoule()
{
    // Aucun temps n'est mesure ici : Salle3 signale l'expiration.
    if (!estDesamorcee())
    {
        defiPerdu = true;
    }
}

void Bombe::reinitialiser()
{
    // Conserve le nombre de reponses necessaires pour une nouvelle partie.
    nombreBonnesReponses = 0;
    defiCommence = false;
    defiPerdu = false;
}
