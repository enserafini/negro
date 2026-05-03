#pragma once
#include "raylib.h"

class ParteDeTren {
private:
    bool esLocomotora;
    bool mostrarNumero;
    int numero;

    Texture2D textura;
    Rectangle source;
    Rectangle dest;

public:
    ParteDeTren();
    ParteDeTren(bool esLoc, int num, Vector2 pos);

    void Dibujar();
    void SetPos(Vector2 pos);
    void SetNumero(int num);
    void SetMostrarNumero(bool mostrar);

    float GetAncho();
    int GetNumero();

    Rectangle GetHitbox();
};