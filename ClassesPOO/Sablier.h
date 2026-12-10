#pragma once
#include<iostream>
#include<string>
#include <chrono>
using namespace std;

class Sablier
{
private:
    int dureeSecondes;
    bool tempsParImages = false;
    float secondesEcoulees = 0.0f;
    bool demarre;
    chrono::steady_clock::time_point instantDepart;

public:
    explicit Sablier(int dureeInitialeSecondes);
    void demarrer();
    void utiliserTempsParImages();
    void actualiser(float dt);
    void retirerTemps(float secondes);
    int getTempsRestant() const;
    bool estEcoule() const;
    bool estDemarre() const;
    void reinitialiser();
    void afficherTempsRestant() const;
};


