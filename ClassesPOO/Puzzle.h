#pragma once
#include<iostream>
#include<string>
using namespace std;

// Represente le puzzle a pieces de la premiere salle.
class Puzzle
{
private:
    int nombrePiecesNecessaires; // Nombre total de pieces a trouver.
    int nombrePiecesTrouvees;    // Nombre de pieces deja recuperees.
    bool resolu;                // Vrai lorsque toutes les pieces sont trouvees.

public:
    // Un nombre inferieur a 1 est remplace par 1.
    explicit Puzzle(int nombrePieces);

    // Ajoute une piece et renvoie faux si le puzzle est deja complet.
    bool ajouterPiece();

    // Ces methodes const consultent le puzzle sans le modifier.
    int getNombrePiecesNecessaires() const;
    int getNombrePiecesTrouvees() const;
    bool estResolu() const;
    void afficherProgression() const;

    // Remet le puzzle dans son etat initial.
    void reinitialiser();
};


