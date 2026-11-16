#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if ! command -v em++ >/dev/null 2>&1; then
    SDK_ENV="${EMSDK_ENV:-$HOME/emsdk/emsdk_env.sh}"
    if [[ ! -f "$SDK_ENV" ]]; then
        echo "Emscripten introuvable. Definir EMSDK_ENV ou activer emsdk_env.sh." >&2
        exit 1
    fi
    source "$SDK_ENV"
fi
em++ --version
RAYLIB_WEB_DIR="${RAYLIB_WEB_DIR:-/home/salah/raylib-web-build}"
RAYLIB_LIB="${RAYLIB_LIB:-}"
RAYLIB_INCLUDE="${RAYLIB_INCLUDE:-}"
if [[ -z "$RAYLIB_LIB" ]]; then
    RAYLIB_LIB=$(find "$RAYLIB_WEB_DIR" -type f -name libraylib.a -print -quit)
fi
if [[ -z "$RAYLIB_INCLUDE" ]]; then
    header=$(find "$RAYLIB_WEB_DIR" -type f -name raylib.h -print -quit)
    [[ -z "$header" ]] || RAYLIB_INCLUDE=$(dirname "$header")
fi
if [[ ! -f "$RAYLIB_LIB" || ! -f "$RAYLIB_INCLUDE/raylib.h" || ! -f "$RAYLIB_INCLUDE/raymath.h" ]]; then
    echo "raylib Web incomplete: definir RAYLIB_LIB et RAYLIB_INCLUDE (raylib.h + raymath.h)." >&2
    exit 1
fi
mkdir -p dist
em++ src/DemoPartieB3D_Web.cpp src/ScenePartieB3D.cpp src/ReceptionDecor.cpp \
    ../ClassesPOO/*.cpp \
    -I src -I ../PartieB3D -I ../ClassesPOO -I "$RAYLIB_INCLUDE" "$RAYLIB_LIB" \
    -std=c++17 -O2 -Wall -Wextra -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2 \
    -sUSE_GLFW=3 -sMIN_WEBGL_VERSION=1 -sMAX_WEBGL_VERSION=2 \
    -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=8388608 -sASSERTIONS=1 \
    -sENVIRONMENT=web --preload-file assets@/assets \
    -sMINIFY_HTML=0 --shell-file shell.html -o dist/index.html
echo "Compilation terminee : web/dist/index.html"
