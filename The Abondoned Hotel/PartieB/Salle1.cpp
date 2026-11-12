#include "Salle1.h"
#include <algorithm>
#include <iostream>

Salle1::Salle1(int dureeSecondes)
    : Salle(1, "La chambre du puzzle", dureeSecondes), puzzle(5),
      commencee(false), puzzleAssemble(false), cleRecuperee(false), bonusObtenu(false)
{
}
void Salle1::demarrer()
{
    Salle::demarrer();
    commencee = true;
}
void Salle1::afficherInformations() const
{
    Salle::afficherInformations();
    puzzle.afficherProgression();
    std::cout << "Puzzle assemble : " << (puzzleAssemble ? "oui" : "non") << '\n';
}
bool Salle1::ramasserPiece(int identifiant)
{
    if (!commencee || estTerminee() || identifiant < 1 || identifiant > 5
        || std::find(piecesTrouvees.begin(), piecesTrouvees.end(), identifiant) != piecesTrouvees.end())
        return false;
    if (!puzzle.ajouterPiece())
        return false;
    piecesTrouvees.push_back(identifiant);
    return true;
}
bool Salle1::assemblerPuzzle()
{
    // Puzzle gere la collecte ; Salle1 impose une action d'assemblage distincte.
    if (!commencee || estTerminee() || puzzleAssemble || !puzzle.estResolu())
        return false;
    puzzleAssemble = true;
    return true;
}
bool Salle1::cleDisponible() const
{
    return commencee && puzzleAssemble && !cleRecuperee;
}
bool Salle1::recupererCle()
{
    if (!cleDisponible() || estTerminee())
        return false;
    cleRecuperee = true;
    // Le bonus est memorise au moment de la recuperation de la cle.
    bonusObtenu = !tempsEcoule();
    terminer();
    return true;
}
int Salle1::getNombrePiecesTrouvees() const { return puzzle.getNombrePiecesTrouvees(); }
bool Salle1::estPuzzleAssemble() const { return puzzleAssemble; }
bool Salle1::bonusDisponible() const { return bonusObtenu; }
bool Salle1::peutTerminer() const { return cleRecuperee; }
