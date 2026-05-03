#pragma once
#include "raylib.h"
#include "ParteDeTren.h"
#include "Calculadora.h"
#include <vector>

using namespace std;

class Juego {
private:
    Texture2D fondo, plataforma, puerta;
    Rectangle sourceFondo, sourcePlataforma, sourcePuerta;
    Rectangle destFondo, destPlataforma[4], destPuerta;

    Music musicaFondo;
    Sound sonidoVictoria;
    Sound sonidoDerrota;
    Sound sonidoAcierto;
    Sound sonidoFalla;

    Vector2 origin;
    float rotation;

    ParteDeTren locomotora;

    vector<ParteDeTren> vagonesTren;
    vector<ParteDeTren> vagonesMapa;

    Calculadora calculadora;

    float x;
    float velocidad;

    float pisos[4];
    int pisoActual;

    int indiceVagonPendiente;

    bool gano, perdio;

public:
    Juego();

    void Actualizar();
    void Dibujar();

    void ReordenarTren();
    void ChequearBordes();
    void ChequearColisiones();
    void ResolverResultadoCalculadora();

    void GenerarVagonesMapa();

    float CalcularAnchoTren();

    void AgregarVagon(int numero);
    void QuitarVagon();

    void SetGano(bool g);
    void SetPerdio(bool p);

    bool GetGano();
    bool GetPerdio();
};