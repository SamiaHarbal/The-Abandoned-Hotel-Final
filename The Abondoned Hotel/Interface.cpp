#include "Interface.h"
#include "Joueur.h"
#include <algorithm>
#include <utility>
namespace {
Rectangle boutonSalle(int index){return {100,float(400+index*55),920,44};}
}
Interface::Interface() = default;
Interface::~Interface() = default;
void Interface::actualiser(float dt) { tempsMessage = std::max(0.0f, tempsMessage - dt); }
void Interface::afficherMessage(std::string texte, float duree)
{
    message = std::move(texte);
    tempsMessage = std::max(0.0f, duree);
}
void Interface::basculerInventaire() { inventaireVisible = !inventaireVisible; }
void Interface::dessinerMenu(bool partieCommencee) const
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.85f));
    DrawText("THE ABANDONED HOTEL", 100, 160, 38, RAYWHITE);
    DrawText(partieCommencee ? "ENTREE : reprendre" : "ENTREE : commencer", 100, 240, 26, GOLD);
    DrawText("ECHAP : quitter", 100, 290, 22, LIGHTGRAY);
    if (!IsWindowFocused())
        DrawText("Cliquez dans cette fenetre, puis appuyez sur ENTREE", 100, 340, 20, GOLD);
    DrawText("TAB : curseur | I : inventaire | R : recommencer", 100, 440, 20, GOLD);
}
int Interface::choisirSallePartieB(const std::vector<int>& touches) const
{
    const int touchesClavier[]={KEY_ONE,KEY_TWO,KEY_THREE};
    const int touchesPave[]={KEY_KP_1,KEY_KP_2,KEY_KP_3};
    for(int i=0;i<3;++i){
        auto pressee=[&](int key){return IsKeyPressed(key)||std::find(touches.begin(),touches.end(),key)!=touches.end();};
        if(pressee(touchesClavier[i])||pressee(touchesPave[i]))return i+1;
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            const auto p=GetMousePosition();const auto r=boutonSalle(i);
            if(p.x>=r.x && p.x<=r.x+r.width && p.y>=r.y && p.y<=r.y+r.height)return i+1;
        }
    }
    return 0;
}
void Interface::dessinerInformations(const Joueur& joueur, bool capture, const std::string& interaction) const
{
    DrawRectangle(0, 0, GetScreenWidth(), 100, Fade(BLACK, 0.7f));
    DrawText("THE ABANDONED HOTEL", 20, 12, 26, RAYWHITE);
    DrawText("ZQSD/WASD/Fleches : marcher | Souris : regarder | E : interagir | I : inventaire", 20, 46, 18, LIGHTGRAY);
    DrawText(TextFormat("TAB : curseur | ECHAP : menu | F3 : diagnostic | Bonus : %i", joueur.getBonus()), 20, 74, 18, GOLD);
    if (capture)
    {
        int x = GetScreenWidth()/2, y = GetScreenHeight()/2;
        DrawLine(x-5,y,x+5,y,RAYWHITE); DrawLine(x,y-5,x,y+5,RAYWHITE);
    }
    else DrawText("Souris liberee - TAB pour reprendre", 20, 115, 20, GOLD);
    if (!interaction.empty()) DrawText(interaction.c_str(), 20, GetScreenHeight()-90, 20, GOLD);
    if (tempsMessage > 0) DrawText(message.c_str(), 20, GetScreenHeight()-55, 20, RAYWHITE);
    dessinerInventaire(joueur);
}

void Interface::dessinerInventaire(const Joueur& joueur) const
{
    if (inventaireVisible)
    {
        DrawRectangle(20, 150, 440, 340, Fade(BLACK, 0.85f));
        DrawText("INVENTAIRE", 35, 165, 24, GOLD);
        int y = 205;
        if (joueur.getInventaire().empty()) DrawText("Vide",35,y,20,LIGHTGRAY);
        for (const auto& id : joueur.getInventaire())
        {
            if (y > 450) { DrawText("...",35,y,20,LIGHTGRAY); break; }
            DrawText(id.c_str(),35,y,20,RAYWHITE); y += 25;
        }
    }
}


void Interface::dessinerDiagnostic(const std::string& texte) const
{
    DrawRectangle(0, GetScreenHeight() - 160, GetScreenWidth(), 160, Fade(BLACK, 0.9f));
    DrawText(texte.c_str(), 12, GetScreenHeight() - 150, 16, LIME);
}


