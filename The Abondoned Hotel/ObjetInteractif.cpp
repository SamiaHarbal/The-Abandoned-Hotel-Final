#include "ObjetInteractif.h"
#include "Joueur.h"
#include <utility>
#include <stdexcept>

ObjetInteractif::ObjetInteractif(std::string id, TypeObjet typeObjet, Vector3 emplacement, Action interaction)
    : identifiant(std::move(id)), type(typeObjet), position(emplacement), action(std::move(interaction))
{
    if (identifiant.empty()) throw std::invalid_argument("Identifiant vide");
}
ObjetInteractif::~ObjetInteractif() = default;
const std::string& ObjetInteractif::getIdentifiant() const { return identifiant; }
TypeObjet ObjetInteractif::getType() const { return type; }
const Vector3& ObjetInteractif::getPosition() const { return position; }
bool ObjetInteractif::estActif() const { return actif; }
bool ObjetInteractif::estAPortee(const Joueur& joueur) const
{
    const Vector3 p = joueur.getPosition();
    const float dx = p.x - position.x;
    const float dy = p.y - position.y;
    const float dz = p.z - position.z;
    return actif && dx * dx + dy * dy + dz * dz <= 4.0f;
}
bool ObjetInteractif::interagir(Joueur& joueur)
{
    if (!estAPortee(joueur)) return false;
    bool reussite = false;
    if (action) reussite = action(joueur);
    else if (type == TypeObjet::Bonus) { joueur.ajouterBonus(1); reussite = true; }
    else if (type != TypeObjet::Mecanisme) reussite = joueur.ajouterObjet(identifiant);
    if (reussite) actif = false;
    return reussite;
}
void ObjetInteractif::dessiner() const
{
    if (!actif) return;
    DrawCube(position, 0.35f, 0.35f, 0.35f, type == TypeObjet::Bonus ? GREEN : GOLD);
    DrawCubeWires(position, 0.35f, 0.35f, 0.35f, DARKBROWN);
}
