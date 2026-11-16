#include "Puzzle.h"
#include <iostream>

Puzzle::Puzzle(int nombrePieces)
    : nombrePiecesNecessaires(nombrePieces), nombrePiecesTrouvees(0), resolu(false)
{
    // Le puzzle doit demander au moins une piece.
    if (nombrePiecesNecessaires < 1)
    {
        nombrePiecesNecessaires = 1;
    }
}

bool Puzzle::ajouterPiece()
{
    // On ne peut pas depasser le nombre de pieces necessaires.
    if (resolu)
    {
        return false;
    }

    nombrePiecesTrouvees++;

    // Le puzzle est automatiquement complete a la derniere piece.
    if (nombrePiecesTrouvees == nombrePiecesNecessaires)
    {
        resolu = true;
    }

    return true;
}

int Puzzle::getNombrePiecesNecessaires() const
{
    return nombrePiecesNecessaires;
}

int Puzzle::getNombrePiecesTrouvees() const
{
    return nombrePiecesTrouvees;
}

bool Puzzle::estResolu() const
{
    return resolu;
}

void Puzzle::afficherProgression() const
{
    std::cout << "Pieces trouvees : " << nombrePiecesTrouvees
              << " / " << nombrePiecesNecessaires << '\n';
}

void Puzzle::reinitialiser()
{
    nombrePiecesTrouvees = 0;
    resolu = false;
}
