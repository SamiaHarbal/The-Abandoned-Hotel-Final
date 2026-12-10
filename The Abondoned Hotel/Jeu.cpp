#include "Jeu.h"
#include<iostream>
int Jeu::executer()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "The Abandoned Hotel");
    if (!IsWindowReady()) return 1;

    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    while (!WindowShouldClose())
    {
        if (menuVisible && IsKeyPressed(KEY_ESCAPE)) break;
        actualiser(GetFrameTime());
        BeginDrawing();
        dessiner();
        EndDrawing();
    }
    capturerSouris(false);
    partieB.vue.libererRessources();
    CloseWindow();
    return 0;
}

void Jeu::capturerSouris(bool capturer)
{
    sourisCapturee = capturer;
    if (capturer)
    {
        DisableCursor();
        joueur.reinitialiserSouris();
    }
    else EnableCursor();
}

void Jeu::demarrerPartie()
{
    joueur = Joueur{};
    partieB.commencer(false);
    joueur.placerDansSalle({0.0f, 1.65f, 5.5f});
    partieCommencee = true;
    menuVisible = false;
    capturerSouris(true);
}

void Jeu::actualiser(float dt)
{
    if (!IsWindowFocused())
    {
        if (sourisCapturee) capturerSouris(false);
        return;
    }
    if (menuVisible)
    {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
        {
            if (!partieCommencee) demarrerPartie();
            else
            {
                menuVisible = false;
                capturerSouris(!partieB.questionOuverte && !partieB.etat.defaite && !partieB.etat.victoire);
            }
        }
        return;
    }
    if (IsKeyPressed(KEY_ESCAPE))
    {
        menuVisible = true;
        capturerSouris(false);
        return;
    }
    if (IsKeyPressed(KEY_R))
    {
        demarrerPartie();
        return;
    }
    if (IsKeyPressed(KEY_I)) interfaceJeu.basculerInventaire();
    interfaceJeu.actualiser(dt);

    if (!partieB.avancerTemps(dt))
    {
        if (sourisCapturee) capturerSouris(false);
        return;
    }

    if (partieB.questionOuverte)
    {
        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) partieB.repondre(1);
        else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) partieB.repondre(2);
        else if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) partieB.repondre(3);
        if (!partieB.questionOuverte && !partieB.etat.defaite) capturerSouris(true);
        return;
    }

    if (IsKeyPressed(KEY_TAB)) capturerSouris(!sourisCapturee);
    else if (!sourisCapturee && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) capturerSouris(true);
    if (sourisCapturee)
        joueur.actualiser(dt, [](Vector3 p) {
            return p.x >= -6.25f && p.x <= 6.25f && p.z >= -7.1f && p.z <= 7.1f;
        });

    const auto salle = partieB.etat.salle;
    partieB.vue.actualiser(partieB.etat, joueur.getCamera(), sourisCapturee && IsKeyPressed(KEY_E));
    partieB.action(partieB.vue.prendreAction());
    if (partieB.etat.salle != salle) joueur.placerDansSalle({0.0f, 1.65f, 5.5f});
    if (partieB.questionOuverte || partieB.etat.victoire || partieB.etat.defaite)
        capturerSouris(false);
}

void Jeu::dessiner() const
{
    if (!partieCommencee) ClearBackground(BLACK);
    else
    {
        partieB.vue.dessiner(partieB.etat, joueur.getCamera());
        interfaceJeu.dessinerInventaire(joueur);
        partieB.dessinerEtat();
    }
    if (menuVisible) interfaceJeu.dessinerMenu(partieCommencee);
}
