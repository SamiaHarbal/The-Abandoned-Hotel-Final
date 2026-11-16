#pragma once
#include "raylib.h"
#include <array>
namespace hotel3d {
// Owns GPU resources; construct after InitWindow, release before CloseWindow.
class ReceptionDecor {
    std::array<Texture2D, 8> textures_{};
    Model cube_{};
    Shader shader_{};
    int eyeLocation_ = -1;
    int readableLocation_ = -1;
    int materialLocation_ = -1;
    void box(Vector3 p, Vector3 size, int material, Color tint) const;
    void table(float x, float z, float top) const;
    void chair(float x, float z, float angle) const;
    void lamp(float x, float y, float z) const;
    void picture(float x, float z, float angle) const;
    void accessories() const;
    void paper(float x, float y, float z, float angle) const;
public:
    ReceptionDecor() = default;
    ReceptionDecor(const ReceptionDecor&) = delete;
    ReceptionDecor& operator=(const ReceptionDecor&) = delete;
    void load();
    void release();
    void draw(Vector3 eye) const;
    void drawObject(Vector3 p, int kind, bool selected) const;
};
}
