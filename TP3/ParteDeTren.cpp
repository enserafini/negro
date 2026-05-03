#include "ParteDeTren.h"

ParteDeTren::ParteDeTren() {
    esLocomotora = false;
    mostrarNumero = false;
    numero = -1;
    textura = {};
    source = {};
    dest = {};
}

ParteDeTren::ParteDeTren(bool esLoc, int num, Vector2 pos) {
    esLocomotora = esLoc;
    numero = num;

    if (esLocomotora) {
        mostrarNumero = false;
        textura = LoadTexture("assets/texturas/locomotora.png");
    }
    else {
        mostrarNumero = num >= 0;
        textura = LoadTexture("assets/texturas/vagon.png");
    }

    source = { 0, 0, (float)textura.width, (float)textura.height };
    dest = { pos.x, pos.y, (float)textura.width, (float)textura.height };
}

void ParteDeTren::Dibujar() {
    DrawTexturePro(textura, source, dest, { 0, 0 }, 0.0f, RAYWHITE);

    if (!esLocomotora && mostrarNumero) {
        DrawText(TextFormat("%i", numero), dest.x + 70, dest.y + 15, 20, GREEN);
    }
}

void ParteDeTren::SetPos(Vector2 pos) {
    dest.x = pos.x;
    dest.y = pos.y;
}

void ParteDeTren::SetNumero(int num) {
    numero = num;
}

void ParteDeTren::SetMostrarNumero(bool mostrar) {
    mostrarNumero = mostrar;
}

float ParteDeTren::GetAncho() {
    return dest.width;
}

int ParteDeTren::GetNumero() {
    return numero;
}

Rectangle ParteDeTren::GetHitbox() {
    return dest;
}