#pragma once
#include <ScenePartieB3D.h>
#include "Salle1.h"
#include "Salle2.h"
#include "Salle3.h"
#include <algorithm>
#include <string>

// Adaptateur commun aux demonstrations native et Web.
// EtatAffichage reste la structure de lecture du contrat de la Partie A.
namespace hotel3d {

struct QuestionTest {
    std::string enonce;
    const char* choix[3]{};
    TypeAction source = TypeAction::Aucune;
};

struct Demo {
    EtatAffichage etat{};
    ScenePartieB3D vue{};
    Salle1 salle1{180};
    Salle2 salle2{{Question("Completez la suite : 2, 4, 6, ...", "2")}, false, 140};
    Salle3 salle3{{Question("Capitale du Maroc ?", "1"),
                   Question("Combien font 7 + 5 ?", "2"),
                   Question("Ocean a l'ouest du Maroc ?", "1")}, false, false, 180};
    Question questionIndice{"Quelle est la capitale du Maroc ?", "2"};

    Salle& salleActive() {
        if (etat.salle == SalleId::Reception) return salle1;
        if (etat.salle == SalleId::Chambre13) return salle2;
        return salle3;
    }
    void synchroniser() {
        etat.secondesRestantes = salleActive().getTempsRestant();
        etat.piecesTrouvees = salle1.getNombrePiecesTrouvees();
        etat.cleVisible = salle1.estPuzzleAssemble();
        etat.cleRecuperee = salle1.peutTerminer();
        etat.enigmeSalle2Resolue = salle2.enigmesResolues();
        etat.questionsReussies = salle3.getNombreQuestionsReussies();
        etat.bombeDesamorcee = salle3.bombeDesamorcee();
    }
    bool questionOuverte = false;
    QuestionTest question{};
    bool indiceDejaReussi = false;
    bool controlesDemo_ = true;

    void commencer(bool controlesDemo = true) {
        controlesDemo_ = controlesDemo;
        etat = EtatAffichage{};
        etat.message = "Salle 1 : trouvez les 5 pieces du puzzle.";
        salle1 = Salle1(180);
        salle2 = Salle2({Question("Completez la suite : 2, 4, 6, ...", "2")}, false, 140);
        salle3 = Salle3({Question("Capitale du Maroc ?", "1"),
                        Question("Combien font 7 + 5 ?", "2"),
                        Question("Ocean a l'ouest du Maroc ?", "1")}, false, false, 180);
        questionIndice.reinitialiser();
        salle1.utiliserTempsParImages();
        salle2.utiliserTempsParImages();
        salle3.utiliserTempsParImages();
        salle1.demarrer();
        synchroniser();
        indiceDejaReussi = false;
        questionOuverte = false;
        question = QuestionTest{};
        vue.bloquerInteractions(false);
        if (controlesDemo_) vue.entrerDansSalle(SalleId::Reception);
    }
    bool verifierTempsEcoule() {
        if (etat.victoire || !salleActive().tempsEcoule()) return false;
        synchroniser();
        etat.defaite = true;
        etat.message = "Temps écoulé !";
        questionOuverte = false;
        vue.bloquerInteractions(true);
        return true;
    }
    void allerVers(SalleId salle) {
        etat.salle = salle;
        salleActive().demarrer();
        synchroniser();
        if (controlesDemo_) vue.entrerDansSalle(salle);
    }
    void poserQuestion(TypeAction type) {
        if (type == TypeAction::DemanderIndice) {
            question = {"Quelle est la capitale du Maroc ?",
                {"1. Casablanca", "2. Rabat", "3. Fes"}, type};
        } else if (type == TypeAction::ResoudreEnigme) {
            question = {"Completez la suite : 2, 4, 6, ...",
                {"1. 7", "2. 8", "3. 10"}, type};
        } else {
            switch (etat.questionsReussies) {
            case 0:
                question = {"Question 1 : capitale du Maroc ?",
                    {"1. Rabat", "2. Marrakech", "3. Agadir"}, type}; break;
            case 1:
                question = {"Question 2 : combien font 7 + 5 ?",
                    {"1. 13", "2. 12", "3. 11"}, type}; break;
            default:
                question = {"Question 3 : ocean a l'ouest du Maroc ?",
                    {"1. Atlantique", "2. Indien", "3. Pacifique"}, type}; break;
            }
        }
        questionOuverte = true;
        vue.bloquerInteractions(true);
    }
    void repondre(int choix) {
        if (etat.victoire || etat.defaite || verifierTempsEcoule() || !questionOuverte) return;
        const TypeAction source = question.source;
        bool correct = false;
        const std::string reponse = std::to_string(choix);
        if (source == TypeAction::DemanderIndice)
            correct = questionIndice.verifierReponse(reponse);
        else if (source == TypeAction::ResoudreEnigme)
            correct = salle2.repondreEnigme(1, reponse);
        else if (source == TypeAction::QuestionBombe)
            correct = salle3.repondreQuestion(salle3.getNombreQuestionsReussies() + 1, reponse);
        synchroniser();
        questionOuverte = false;
        vue.bloquerInteractions(false);
        if (source == TypeAction::DemanderIndice) {
            if (correct) {
                indiceDejaReussi = true;
                etat.message = "Indice : regardez aussi pres du comptoir central.";
            } else {
                salle1.retirerTemps(10.0f);
                synchroniser();
                etat.message = "Mauvaise reponse : -10 secondes. Vous pouvez reessayer.";
            }
        } else if (source == TypeAction::ResoudreEnigme) {
            if (correct) {
                synchroniser();
                etat.message = "Enigme resolue ! Vous pouvez chercher la porte.";
            } else etat.message = "Ce n'est pas la bonne reponse. Reessayez.";
        } else if (source == TypeAction::QuestionBombe) {
            if (correct) {
                etat.message = "Bonne reponse ! Continuez le defi.";
                if (etat.questionsReussies >= etat.nombreQuestions) {
                    synchroniser();
                    etat.message = "Bombe fictive desamorcee ! Trouvez la carte et sortez.";
                }
            } else if (!correct) {
                etat.message = "Mauvaise reponse. Le compteur continue, reessayez.";
            }
        }
        verifierTempsEcoule();
    }
    void action(Action3D a) {
        if (etat.victoire || etat.defaite || verifierTempsEcoule()) return;
        switch (a.type) {
        case TypeAction::RamasserPiece:
            if (etat.salle == SalleId::Reception && salle1.ramasserPiece(a.indice + 1)) {
                etat.piecesRecuperees[static_cast<size_t>(a.indice)] = true;
                synchroniser();
                etat.message = "Piece ramassee !";
                if (etat.piecesTrouvees == 5) {
                    salle1.assemblerPuzzle();
                    synchroniser();
                    etat.message = "Puzzle termine ! La cle est apparue pres du comptoir.";
                }
            }
            break;
        case TypeAction::DemanderIndice:
            if (indiceDejaReussi) etat.message = "Indice connu : regardez pres du comptoir central.";
            else poserQuestion(a.type);
            break;
        case TypeAction::RamasserCle:
            if (salle1.recupererCle()) { synchroniser(); etat.message = "Cle ajoutee a l'inventaire."; }
            break;
        case TypeAction::FouillerCoffre:
            salle2.ramasserObjet(1);
            if (etat.bonusSalle1) salle2.utiliserBonus();
            etat.coffreOuvert = true;
            etat.message = etat.bonusSalle1 ? "Bonus Salle 1 : le coffre donne un indice utile !"
                                            : "Dans le coffre : un indice pour la devinette.";
            break;
        case TypeAction::ResoudreEnigme:
            poserQuestion(a.type);
            break;
        case TypeAction::QuestionBombe:
            if (etat.secondesRestantes > 0) poserQuestion(a.type);
            break;
        case TypeAction::RecupererCarte:
            etat.carteRecuperee = salle3.recupererCarte() || etat.carteRecuperee;
            etat.message = "Vous trouvez la carte d'acces dans le sac.";
            break;
        case TypeAction::OuvrirPorte:
            if (etat.salle == SalleId::Reception) {
                if (!salle1.peutTerminer()) etat.message = "La porte est fermee : trouvez la cle du puzzle.";
                else {
                    etat.bonusSalle1 = !salle1.tempsEcoule();
                    salle2 = Salle2({Question("Completez la suite : 2, 4, 6, ...", "2")}, etat.bonusSalle1, 140);
                    salle2.utiliserTempsParImages();
                    allerVers(SalleId::Chambre13);
                    etat.message = etat.bonusSalle1 ? "Salle 2 : vous gardez un bonus animal (prototype)."
                                                   : "Salle 2 : sans bonus, le defi est plus difficile.";
                }
            } else if (etat.salle == SalleId::Chambre13) {
                if (!salle2.peutTerminer()) etat.message = "Porte fermee : repondez a l'enigme.";
                else {
                    salle2.sortir();
                    etat.bonusSalle2 = salle2.deuxiemeBonusDisponible();
                    salle3 = Salle3({Question("Capitale du Maroc ?", "1"),
                                    Question("Combien font 7 + 5 ?", "2"),
                                    Question("Ocean a l'ouest du Maroc ?", "1")},
                                    etat.bonusSalle1, etat.bonusSalle2, 180);
                    salle3.utiliserTempsParImages();
                    allerVers(SalleId::SousSol);
                    etat.message = "Salle 3 : desamorcez le defi fictif, trouvez la carte, sortez !";
                }
            } else {
                if (!salle3.peutTerminer())
                    etat.message = "Sortie impossible : bombe desamorcee ET carte necessaires.";
                else if (salle3.sortir()) { etat.victoire = true; etat.message = "Vous avez quitte The Abandoned Hotel !"; }
            }
            break;
        default: break;
        }
    }
    bool avancerTemps(float dt) {
        if (etat.victoire || etat.defaite) return false;
        // Le temps reste actif pendant les questions, comme dans le jeu final.
        salleActive().actualiserTemps(std::min(dt, 0.2f));
        salle3.actualiserEtat();
        synchroniser();
        return !verifierTempsEcoule();
    }
    void actualiser(float dt) {
        if (IsKeyPressed(KEY_R)) { commencer(); return; }
        if (!avancerTemps(dt)) return;
        if (questionOuverte) {
            int reponse = 0;
            if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) reponse = 1;
            if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) reponse = 2;
            if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) reponse = 3;
            if (reponse != 0) repondre(reponse);
            return;
        }
        vue.actualiser(dt, etat);
        action(vue.prendreAction());
    }
    void dessinerQuestion() const {
        if (!questionOuverte) return;
        const int w = GetScreenWidth(), h = GetScreenHeight();
        DrawRectangle(0, 0, w, h, Fade(BLACK, 0.75f));
        const int bx = w/2-340, by = h/2-145;
        DrawRectangle(bx, by, 680, 300, Color{27, 39, 47, 255});
        DrawRectangleLines(bx, by, 680, 300, Color{220, 184, 107, 255});
        DrawText("QUESTION / ENIGME", bx+24, by+24, 25, Color{238, 199, 126, 255});
        DrawText(question.enonce.c_str(), bx+24, by+70, 21, RAYWHITE);
        for (int i = 0; i < 3; ++i)
            DrawText(question.choix[i], bx+33, by+111+i*34, 21, LIGHTGRAY);
        DrawText("Appuyez sur 1, 2 ou 3 pour repondre.", bx+24, by+252, 18, Color{202, 230, 226, 255});
    }
    void dessinerEtat() const {
        if (questionOuverte) dessinerQuestion();
        if (etat.victoire || etat.defaite) {
            const int w = GetScreenWidth(), h = GetScreenHeight();
            DrawRectangle(0, 0, w, h, Fade(BLACK, 0.84f));
            DrawText(etat.victoire ? "VICTOIRE !" : "GAME OVER",
                     w/2-155, h/2-55, 44, etat.victoire ? GREEN : RED);
            DrawText(etat.message.c_str(), w/2-265, h/2+16, 20, RAYWHITE);
            DrawText("R : recommencer", w/2-155, h/2+65, 20, LIGHTGRAY);
        }
    }
    void dessiner() const {
        vue.dessiner(etat);
        dessinerEtat();
        DrawText("DEMO INDEPENDANTE - R pour recommencer", 24, 140, 14,
                 Color{181, 192, 197, 255});
    }
};
} // namespace

using hotel3d::Demo;
using hotel3d::SalleId;
using hotel3d::TypeAction;
