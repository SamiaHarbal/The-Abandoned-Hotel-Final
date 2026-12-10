#pragma once
#include "Salle.h"
#include "Question.h"
#include <vector>
using namespace std;
class Salle2 : public Salle
{
private:
    vector<Question> enigmes;
    bool coffreFacultatif = false;
    vector<int> objetsTrouves;
    bool commencee;
    bool bonusSalle1Disponible;
    bool bonusSalle1Utilise;
    bool cleRecuperee;
    bool deuxiemeBonusObtenu;
public:
    Salle2(bool bonusSalle1 = false, int dureeSecondes = 420);
    Salle2(const vector<Question>& enigmes, bool bonusSalle1, int dureeSecondes);
    bool enigmesResolues() const;
    bool sortir();
    void demarrer() override;
    void afficherInformations() const override;
    bool afficherEnigme(int numero) const;
    bool repondreEnigme(int numero, const string& reponse);
    bool ramasserObjet(int identifiant);
    bool utiliserBonus();
    string getIndiceBonus() const;
    bool bonusSalle1Restant() const;
    bool cleDisponible() const;
    bool recupererCle();
    bool deuxiemeBonusDisponible() const;
    bool peutTerminer() const override;
};

