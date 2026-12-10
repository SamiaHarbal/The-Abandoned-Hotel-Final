#pragma once
#include "Salle.h"
#include "Question.h"
#include "Bombe.h"
#include <vector>
using namespace std;
class Salle3 : public Salle
{
private:
    vector<Question> questions;
    Bombe bombe;
    bool commencee;
    bool carteRecuperee;
    bool bonusSalle1Disponible;
    bool bonusSalle2Disponible;
    bool bonusSalle1Utilise;
    bool bonusSalle2Utilise;
    static vector<Question> creerQuestionsExemple();
public:
    Salle3(bool bonusSalle1 = false, bool bonusSalle2 = false, int dureeSecondes = 300);
    Salle3(const vector<Question>& questions, bool bonusSalle1 = false,
           bool bonusSalle2 = false, int dureeSecondes = 300);
    void demarrer() override;
    void afficherInformations() const override;
    bool afficherQuestion(int numero) const;
    bool repondreQuestion(int numero, const string& reponse);
    int getNombreQuestionsReussies() const;
    bool bombeDesamorcee() const;
    bool utiliserBonusSalle1();
    bool utiliserBonusSalle2();
    string getIndiceBonusSalle1() const;
    string getIndiceBonusSalle2() const;
    bool recupererCarte();
    bool peutTerminer() const override;
    bool sortir();
    void actualiserEtat();
    bool estPerdue() const;
};

