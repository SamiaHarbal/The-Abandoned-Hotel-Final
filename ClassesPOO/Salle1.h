#ifndef SALLE1_H
#define SALLE1_H
#include "Salle.h"
#include "Puzzle.h"
#include <vector>

class Salle1 : public Salle
{
private:
    Puzzle puzzle;
    std::vector<int> piecesTrouvees;
    bool commencee;
    bool puzzleAssemble;
    bool cleRecuperee;
    bool bonusObtenu;
public:
    explicit Salle1(int dureeSecondes = 300);
    void demarrer() override;
    void afficherInformations() const override;
    bool ramasserPiece(int identifiant);
    bool assemblerPuzzle();
    bool cleDisponible() const;
    bool recupererCle();
    int getNombrePiecesTrouvees() const;
    bool estPuzzleAssemble() const;
    bool bonusDisponible() const;
    bool peutTerminer() const override;
};
#endif
