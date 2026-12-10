#pragma once
#include <raylib.h>
#include <functional>
#include <string>
#include <vector>
using namespace std;
class Joueur
{
public:
    Joueur();
    ~Joueur();
    void actualiser(float deltaTime, const function<bool(Vector3)>& positionLibre = {});
    void reinitialiserSouris();
    void placerDansSalle(Vector3 position, float orientation = 0.0f);
    const Camera3D& getCamera() const;
    const Vector3& getPosition() const;
    const vector<string>& getInventaire() const;
    bool possedeObjet(const string& id) const;
    bool ajouterObjet(const string& id);
    bool retirerObjet(const string& id);
    int getBonus() const;
    void ajouterBonus(int valeur);
    bool consommerBonus();
private:
    Camera3D camera{};
    bool ignorerProchainDeltaSouris = true;
    float yaw = 0.0f;
    float pitch = 0.0f;
    vector<string> inventaire;
    int bonus = 0;
};



