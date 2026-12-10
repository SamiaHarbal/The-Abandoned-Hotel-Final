#pragma once
#include<iostream>
#include<string>
using namespace std;

// Represente uniquement le defi fictif de la troisieme salle.
// Le temps est gere par Sablier et Salle3.
class Bombe
{
private:
    int nombreReponsesNecessaires;
    int nombreBonnesReponses;
    bool defiCommence;
    bool defiPerdu;

public:
    Bombe();
    // Un nombre inferieur a 1 est remplace par 1.
    explicit Bombe(int nombreReponsesNecessaires);

    void commencerDefi();
    bool enregistrerBonneReponse();
    void gererMauvaiseReponse();

    bool estDesamorcee() const;
    bool estPerdue() const;

    // Salle3 appelle cette methode lorsque son sablier est ecoule.
    void signalerTempsEcoule();
    void reinitialiser();
};


