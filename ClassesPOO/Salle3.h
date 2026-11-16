#ifndef SALLE3_H
#define SALLE3_H
#include "Salle.h"
#include "Question.h"
#include "Bombe.h"
#include <vector>

class Salle3 : public Salle
{
private:
    std::vector<Question> questions;
    Bombe bombe;
    bool commencee;
    bool carteRecuperee;
    bool bonusSalle1Disponible;
    bool bonusSalle2Disponible;
    bool bonusSalle1Utilise;
    bool bonusSalle2Utilise;
    static std::vector<Question> creerQuestionsExemple();
public:
    Salle3(bool bonusSalle1 = false, bool bonusSalle2 = false, int dureeSecondes = 300);
    Salle3(const std::vector<Question>& questions, bool bonusSalle1 = false,
           bool bonusSalle2 = false, int dureeSecondes = 300);
    void demarrer() override;
    void afficherInformations() const override;
    bool afficherQuestion(int numero) const;
    bool repondreQuestion(int numero, const std::string& reponse);
    int getNombreQuestionsReussies() const;
    bool bombeDesamorcee() const;
    bool utiliserBonusSalle1();
    bool utiliserBonusSalle2();
    std::string getIndiceBonusSalle1() const;
    std::string getIndiceBonusSalle2() const;
    bool recupererCarte();
    bool peutTerminer() const override;
    bool sortir();
    void actualiserEtat();
    bool estPerdue() const;
};
#endif
