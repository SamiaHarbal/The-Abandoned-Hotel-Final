#include "DemoJeuPOO.h"
#include <emscripten/emscripten.h>

// Persistent state: browser callbacks outlive main().
void frameWeb(void* context) {
    auto& demo = *static_cast<Demo*>(context);
    demo.actualiser(GetFrameTime());
    BeginDrawing();
    demo.dessiner();
    EndDrawing();
}

int main() {
    InitWindow(1280, 720, "The Abandoned Hotel - Web");
    SetExitKey(KEY_NULL);
    static Demo demo;
    demo.commencer();
    emscripten_set_main_loop_arg(frameWeb, &demo, 0, 1);
    return 0;
}
