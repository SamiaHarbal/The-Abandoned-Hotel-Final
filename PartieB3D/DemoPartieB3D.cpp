#include "DemoJeuPOO.h"

int main() {
    InitWindow(1280, 720, "The Abandoned Hotel - Partie B 3D (demo)");
    SetTargetFPS(60);
    Demo demo;
    demo.commencer();
    while (!WindowShouldClose()) {
        demo.actualiser(GetFrameTime());
        BeginDrawing();
        demo.dessiner();
        EndDrawing();
    }
    demo.vue.libererSouris();
    demo.vue.libererRessources();
    CloseWindow();
    return 0;
}
