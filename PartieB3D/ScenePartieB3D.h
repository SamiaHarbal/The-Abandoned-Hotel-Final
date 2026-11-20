#pragma once

#include "raylib.h"
#include "ReceptionDecor.h"
#include <array>
#include <string>

// PARTIE B : affichage et interactions 3D uniquement.
// Les regles du jeu restent dans vos classes POO existantes.
namespace hotel3d {

enum class SalleId { Reception, Chambre13, SousSol };
enum class TypeAction {
    Aucune,
    RamasserPiece,
    DemanderIndice,
    RamasserCle,
    OuvrirPorte,
    FouillerCoffre,
    ResoudreEnigme,
    QuestionBombe,
    RecupererCarte
};

struct Action3D {
    TypeAction type = TypeAction::Aucune;
    int indice = -1;                 // Identifiant unique d'une piece, si necessaire.
};

// Donnees de lecture pour dessiner le jeu. Le modele POO ou le Jeu fournit ces valeurs.
struct EtatAffichage {
    SalleId salle = SalleId::Reception;
    int secondesRestantes = 180;
    std::array<bool, 5> piecesRecuperees{};
    int piecesTrouvees = 0;
    bool cleVisible = false;
    bool cleRecuperee = false;
    bool bonusSalle1 = false;
    bool coffreOuvert = false;
    bool enigmeSalle2Resolue = false;
    bool bonusSalle2 = false;
    int questionsReussies = 0;
    int nombreQuestions = 3;
    bool bombeDesamorcee = false;
    bool carteRecuperee = false;
    bool victoire = false;
    bool defaite = false;
    std::string message = "Explorez la salle.";
};

class ScenePartieB3D {
private:
    struct Objet3D {
        TypeAction action;
        int indice;
        Vector3 position;
        const char* nom;
        Color couleur;
    };

    ReceptionDecor reception_;
    Camera3D camera_{};
    SalleId salleAffichee_ = SalleId::Reception;
    float orientation_ = 0.0f;
    float inclinaison_ = 0.0f;
    bool sourisCapturee_ = false;
    bool interactionBloquee_ = false;
    Action3D prochaineAction_{};
    std::string nomCible_;
    Vector3 positionCible_{};
    bool cibleValide_ = false;

    void deplacerCamera(float dt);
    void choisirCible(const EtatAffichage& etat, const Camera3D& camera);
    void dessinerPiece(const EtatAffichage& etat, const Camera3D& camera) const;
    void dessinerObjets(const EtatAffichage& etat) const;
    void dessinerInterface(const EtatAffichage& etat) const;
    void ajouterObjets(const EtatAffichage& etat, std::array<Objet3D, 10>& objets, int& taille) const;

public:
    ScenePartieB3D();
    void entrerDansSalle(SalleId salle);
    void bloquerInteractions(bool bloquer);
    void actualiser(float dt, const EtatAffichage& etat);
    void dessiner(const EtatAffichage& etat) const;
    void actualiser(const EtatAffichage& etat, const Camera3D& camera, bool interagir);
    void dessiner(const EtatAffichage& etat, const Camera3D& camera) const;
    Action3D prendreAction();
    void libererSouris();
    void libererRessources();
};

} // namespace hotel3d
