#pragma once
#include <raylib.h>
#include <functional>
#include <string>
using namespace std;
class Joueur;

enum class TypeObjet { Cle, Indice, Bonus, Mecanisme };

class ObjetInteractif
{
public:
    using Action = function<bool(Joueur&)>;
    ObjetInteractif(string identifiant, TypeObjet type, Vector3 position, Action action = {});
    ~ObjetInteractif();
    const string& getIdentifiant() const;
    TypeObjet getType() const;
    const Vector3& getPosition() const;
    bool estActif() const;
    bool estAPortee(const Joueur& joueur) const;
    bool interagir(Joueur& joueur);
    void dessiner() const;
private:
    string identifiant;
    TypeObjet type;
    Vector3 position;
    Action action;
    bool actif = true;
};
