#include "raylib.h"
#include "Juego.h"

int main() {
    InitWindow(1280, 800, "Tren Radioactivo");
    InitAudioDevice();

    SetTargetFPS(60);

    Juego juego;

    while (!WindowShouldClose()) {
        juego.Actualizar();

        BeginDrawing();
        juego.Dibujar();
        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();

    return 0;
}