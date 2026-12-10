#include "Joueur.h"
#include <algorithm>
#include <cmath>
#include<iostream>
Joueur::Joueur()
{
    camera.position = { 0.0f, 1.7f, 7.0f };
    camera.target = { 0.0f, 1.7f, 6.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 65.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void Joueur::actualiser(float deltaTime, const function<bool(Vector3)>& positionLibre)
{
    Vector2 mouse = GetMouseDelta();
    if (ignorerProchainDeltaSouris)
    {
        mouse = {0, 0};
        ignorerProchainDeltaSouris = false;
    }
    yaw += mouse.x * 0.0025f;
    pitch = clamp(pitch - mouse.y * 0.0025f, -1.45f, 1.45f);

    const float forward = float(IsKeyDown(KEY_W) || IsKeyDown(KEY_Z) || IsKeyDown(KEY_UP))
        - float(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN));
    const float right = float(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        - float(IsKeyDown(KEY_A) || IsKeyDown(KEY_Q) || IsKeyDown(KEY_LEFT));
    const float length = sqrt(forward * forward + right * right);
    if (length > 0.0f)
    {
        const float step = 3.0f * deltaTime / length;
        const float dx=(sin(yaw)*forward+cos(yaw)*right)*step;
        const float dz=(-cos(yaw)*forward+sin(yaw)*right)*step;
        if (positionLibre)
        {
            
            const int n=max(1,static_cast<int>(ceil(max(abs(dx),abs(dz))/.1f)));
            for(int i=0;i<n;++i)
            {
                Vector3 p=camera.position; p.x+=dx/n;
                if(positionLibre(p)) camera.position=p;
                p=camera.position; p.z+=dz/n;
                if(positionLibre(p)) camera.position=p;
            }
        }
        else
        {
            camera.position.x=clamp(camera.position.x+dx,-9.5f,9.5f);
            camera.position.z=clamp(camera.position.z+dz,-9.5f,9.5f);
        }
    }
    camera.target = {
        camera.position.x + sin(yaw) * cos(pitch),
        camera.position.y + sin(pitch),
        camera.position.z - cos(yaw) * cos(pitch)
    };
}

const Camera3D& Joueur::getCamera() const { return camera; }

Joueur::~Joueur() = default;
const Vector3& Joueur::getPosition() const { return camera.position; }
const vector<string>& Joueur::getInventaire() const { return inventaire; }
int Joueur::getBonus() const { return bonus; }
bool Joueur::possedeObjet(const string& id) const
{
    return find(inventaire.begin(), inventaire.end(), id) != inventaire.end();
}
bool Joueur::ajouterObjet(const string& id)
{
    if (id.empty() || possedeObjet(id)) return false;
    inventaire.push_back(id);
    return true;
}
bool Joueur::retirerObjet(const string& id)
{
    const auto it = find(inventaire.begin(), inventaire.end(), id);
    if (it == inventaire.end()) return false;
    inventaire.erase(it);
    return true;
}
void Joueur::ajouterBonus(int valeur)
{
    if (valeur > 0 && bonus <= 2147483647 - valeur) bonus += valeur;
}
bool Joueur::consommerBonus()
{
    if (bonus == 0) return false;
    --bonus;
    return true;
}

void Joueur::reinitialiserSouris() { ignorerProchainDeltaSouris = true; }


void Joueur::placerDansSalle(Vector3 position, float orientation)
{
    camera.position = {position.x,1.7f,position.z};
    yaw = orientation;
    pitch = 0;
    camera.target = {camera.position.x+sin(yaw),camera.position.y,camera.position.z-cos(yaw)};
    reinitialiserSouris();
}

