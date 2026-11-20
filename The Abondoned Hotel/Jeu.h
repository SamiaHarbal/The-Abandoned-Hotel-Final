#pragma once
#include "Interface.h"
#include "Joueur.h"
#include "ObjetInteractif.h"
#include "DemoJeuPOO.h"

class Jeu
{
public:
    int executer();

private:
    void demarrerPartie();
    void actualiser(float dt);
    void dessiner() const;
    void capturerSouris(bool capturer);

    Joueur joueur;
    Interface interfaceJeu;
    hotel3d::Demo partieB;
    bool menuVisible = true;
    bool partieCommencee = false;
    bool sourisCapturee = false;
};
