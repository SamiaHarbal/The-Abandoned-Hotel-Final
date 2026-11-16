#include "DemoJeuPOO.h"
#include <cstdlib>
#include <iostream>

#define VERIFIER(condition) do { if (!(condition)) { \
    std::cerr << "Echec ligne " << __LINE__ << " : " #condition "\n"; \
    std::exit(1); } } while (false)

void collecter(Demo& jeu) {
    for (int i = 0; i < 5; ++i) jeu.action({TypeAction::RamasserPiece, i});
    VERIFIER(jeu.etat.piecesTrouvees == 5 && jeu.etat.cleVisible);
    jeu.action({TypeAction::RamasserPiece, 0});
    VERIFIER(jeu.etat.piecesTrouvees == 5);
    jeu.action({TypeAction::RamasserCle});
    VERIFIER(jeu.etat.cleRecuperee);
}
void repondre(Demo& jeu, TypeAction type, int choix) {
    jeu.action({type});
    jeu.repondre(choix);
}
void rejoindreSousSol(Demo& jeu) {
    collecter(jeu);
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(jeu.etat.salle == SalleId::Chambre13);
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(jeu.etat.salle == SalleId::Chambre13);
    repondre(jeu, TypeAction::ResoudreEnigme, 1);
    VERIFIER(!jeu.etat.enigmeSalle2Resolue);
    repondre(jeu, TypeAction::ResoudreEnigme, 2);
    VERIFIER(jeu.etat.enigmeSalle2Resolue);
    // Le coffre reste facultatif comme dans la version initiale.
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(jeu.etat.salle == SalleId::SousSol);
    VERIFIER(jeu.etat.secondesRestantes == 180);
}
void desamorcer(Demo& jeu) {
    repondre(jeu, TypeAction::QuestionBombe, 3);
    VERIFIER(jeu.etat.questionsReussies == 0);
    repondre(jeu, TypeAction::QuestionBombe, 1);
    VERIFIER(!jeu.salle3.repondreQuestion(1, "1"));
    repondre(jeu, TypeAction::QuestionBombe, 2);
    repondre(jeu, TypeAction::QuestionBombe, 1);
    VERIFIER(jeu.etat.questionsReussies == 3 && jeu.etat.bombeDesamorcee);
}
int main() {
    Demo jeu;
    jeu.commencer();
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(jeu.etat.salle == SalleId::Reception);
    repondre(jeu, TypeAction::DemanderIndice, 1);
    VERIFIER(jeu.salle1.getTempsRestant() == 170);
    jeu.action({TypeAction::DemanderIndice});
    jeu.actualiser(0.2f);
    VERIFIER(jeu.salle1.getTempsRestant() == 170);
    jeu.repondre(2);
    VERIFIER(jeu.indiceDejaReussi);
    rejoindreSousSol(jeu);
    VERIFIER(jeu.etat.bonusSalle1 && jeu.etat.bonusSalle2);
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(!jeu.etat.victoire);
    desamorcer(jeu);
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(!jeu.etat.victoire);
    jeu.action({TypeAction::RecupererCarte});
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(jeu.etat.victoire);

    jeu.commencer();
    VERIFIER(!jeu.etat.victoire && !jeu.etat.cleRecuperee && !jeu.indiceDejaReussi);
    VERIFIER(jeu.etat.piecesTrouvees == 0 && jeu.etat.secondesRestantes == 180);
    jeu.salle1.actualiserTemps(180);
    collecter(jeu);
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(!jeu.etat.bonusSalle1);
    jeu.action({TypeAction::FouillerCoffre});
    VERIFIER(jeu.etat.coffreOuvert);
    jeu.salle2.actualiserTemps(140);
    repondre(jeu, TypeAction::ResoudreEnigme, 2);
    jeu.action({TypeAction::OuvrirPorte});
    VERIFIER(!jeu.etat.bonusSalle2 && jeu.etat.salle == SalleId::SousSol);
    // La carte peut etre recuperee avant de desamorcer la bombe.
    jeu.action({TypeAction::RecupererCarte});
    desamorcer(jeu);
    jeu.salle3.actualiserTemps(180);
    jeu.actualiser(0);
    VERIFIER(jeu.etat.defaite && !jeu.etat.victoire);

    jeu.commencer();
    rejoindreSousSol(jeu);
    jeu.action({TypeAction::QuestionBombe});
    jeu.salle3.actualiserTemps(180);
    jeu.actualiser(0);
    VERIFIER(jeu.etat.defaite && !jeu.questionOuverte);
    VERIFIER(!jeu.salle3.repondreQuestion(1, "1"));

    // Les interfaces initiales des classes restent utilisables.
    Salle2 originale(false, 420);
    originale.utiliserTempsParImages();
    originale.demarrer();
    VERIFIER(originale.repondreEnigme(1, "3"));
    VERIFIER(originale.repondreEnigme(2, "8"));
    VERIFIER(!originale.cleDisponible());
    VERIFIER(originale.ramasserObjet(1) && originale.ramasserObjet(2));
    VERIFIER(originale.recupererCle() && originale.peutTerminer());
    std::cout << "Integration POO : parcours, erreurs, bonus, temps et redemarrage valides.\n";
}
