#include "Juego.h"
#include <iostream>
#include <cmath>

Juego::Juego()
: locomotora(true, -1, Vector2{ 300, 100 })
{
    gano = false;
    perdio = false;

    pisos[0] = 180;
    pisos[1] = 360;
    pisos[2] = 540;
    pisos[3] = 720;

    fondo = LoadTexture("assets/texturas/fondo2.png");
    plataforma = LoadTexture("assets/texturas/plataforma.png");
    puerta = LoadTexture("assets/texturas/puerta.png");

    musicaFondo = LoadMusicStream("assets/sonidos/musica.mp3");
    sonidoVictoria = LoadSound("assets/sonidos/victoria.mp3");
    sonidoDerrota = LoadSound("assets/sonidos/derrota.mp3");
    sonidoAcierto = LoadSound("assets/sonidos/acierto.mp3");
    sonidoFalla = LoadSound("assets/sonidos/falla.mp3");

    PlayMusicStream(musicaFondo);

    sourceFondo = { 0, 0, (float)fondo.width, (float)fondo.height };
    destFondo = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };

    sourcePlataforma = { 0, 0, (float)plataforma.width, (float)plataforma.height };

    for (int i = 0; i < 4; i++) {
        destPlataforma[i] = {
            0,
            pisos[i] + plataforma.height,
            (float)GetScreenWidth(),
            10
        };
    }

    sourcePuerta = { 0, 0, (float)puerta.width, (float)puerta.height };
    destPuerta = { (float)GetScreenWidth() - 100, pisos[3] - 20, 75, 85 };

    origin = { 0, 0 };
    rotation = 0;

    x = 300;
    velocidad = 4;

    pisoActual = 0;

    indiceVagonPendiente = -1;

    vagonesTren.emplace_back(false, 3, Vector2{ 0, 0 });
    vagonesTren.emplace_back(false, 5, Vector2{ 0, 0 });

    GenerarVagonesMapa();

    ReordenarTren();
}

void Juego::Actualizar() {

    UpdateMusicStream(musicaFondo);
 
    if (gano || perdio) {
        return;
    }

    if (calculadora.EstaActiva()) {
        calculadora.Actualizar();
        ResolverResultadoCalculadora();
        return;
    }

    x += velocidad;

    ChequearColisiones();

    if (CheckCollisionRecs(locomotora.GetHitbox(), destPuerta)) {
        gano = true;
        StopMusicStream(musicaFondo);
        PlaySound(sonidoVictoria);
        return;
    }

    ChequearBordes();
    ReordenarTren();
}

void Juego::Dibujar() {
    ClearBackground(DARKGRAY);

    DrawTexturePro(fondo, sourceFondo, destFondo, origin, rotation, RAYWHITE);

    for (int i = 0; i < 4; i++) {
        DrawTexturePro(plataforma, sourcePlataforma, destPlataforma[i], origin, rotation, RAYWHITE);
    }

    DrawTexturePro(puerta, sourcePuerta, destPuerta, origin, rotation, RAYWHITE);

    for (auto& vagon : vagonesMapa) {
        vagon.Dibujar();
    }

    for (auto& vagon : vagonesTren) {
        vagon.Dibujar();
    }

    locomotora.Dibujar();

    calculadora.Dibujar();

    if (gano) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));
        DrawText("GANASTE", GetScreenWidth() / 2 - 130, GetScreenHeight() / 2 - 40, 50, GREEN);
        DrawText("Llegaste a la puerta final", GetScreenWidth() / 2 - 190, GetScreenHeight() / 2 + 25, 25, WHITE);
    }

    if (perdio) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));
        DrawText("PERDISTE", GetScreenWidth() / 2 - 130, GetScreenHeight() / 2 - 40, 50, RED);
        DrawText("Te quedaste sin vagones", GetScreenWidth() / 2 - 180, GetScreenHeight() / 2 + 25, 25, WHITE);
    }
}

void Juego::ReordenarTren() {
    float y = pisos[pisoActual];

    locomotora.SetPos(Vector2{ x, y });

    float offset = 0;

    for (int i = 0; i < vagonesTren.size(); i++) {
        offset += vagonesTren[i].GetAncho();
        vagonesTren[i].SetPos(Vector2{ x - offset, y });
    }
}

float Juego::CalcularAnchoTren() {
    float anchoTotal = locomotora.GetAncho();

    for (auto& vagon : vagonesTren) {
        anchoTotal += vagon.GetAncho();
    }

    return anchoTotal;
}

void Juego::ChequearBordes() {
    float anchoVagones = CalcularAnchoTren() - locomotora.GetAncho();

    bool todoElTrenSalioPorDerecha = x - anchoVagones > GetScreenWidth();

    if (todoElTrenSalioPorDerecha && pisoActual < 3) {
        pisoActual++;
        x = -locomotora.GetAncho();
    }
}

void Juego::ChequearColisiones() {
    Rectangle hitboxLocomotora = locomotora.GetHitbox();

    for (int i = 0; i < vagonesMapa.size(); i++) {
        if (CheckCollisionRecs(hitboxLocomotora, vagonesMapa[i].GetHitbox())) {
            indiceVagonPendiente = i;
            calculadora.Abrir();
            break;
        }
    }
}

void Juego::ResolverResultadoCalculadora() {
    if (!calculadora.HayResultado()) {
        return;
    }

    if (calculadora.FueAcertada()) {
        PlaySound(sonidoAcierto);

        int resultado = calculadora.GetResultadoCorrecto();
        AgregarVagon(resultado);
    }
    else {
        PlaySound(sonidoFalla);
        QuitarVagon();
    }

    if (indiceVagonPendiente >= 0 && indiceVagonPendiente < vagonesMapa.size()) {
        vagonesMapa.erase(vagonesMapa.begin() + indiceVagonPendiente);
    }

    indiceVagonPendiente = -1;

    calculadora.CerrarResultado();

    ReordenarTren();
}

void Juego::AgregarVagon(int numero) {
    ParteDeTren nuevoVagon(false, numero, Vector2{ 0, 0 });
    nuevoVagon.SetMostrarNumero(true);

    vagonesTren.push_back(nuevoVagon);

    ReordenarTren();
}

void Juego::QuitarVagon() {
    if (!vagonesTren.empty()) {
        vagonesTren.pop_back();
    }

    if (vagonesTren.empty()) {
        perdio = true;
        StopMusicStream(musicaFondo);
        PlaySound(sonidoDerrota);
    }

    ReordenarTren();
}

void Juego::GenerarVagonesMapa() {
    vagonesMapa.clear();

    int posicionesX[6];
    int posicionesPiso[6];

    for (int i = 0; i < 6; i++) {
        posicionesX[i] = -1;
        posicionesPiso[i] = -1;
    }

    int cantidadCreados = 0;

    while (cantidadCreados < 6) {
        int pisoElegido = GetRandomValue(0, 3);
        int xElegida = GetRandomValue(450, GetScreenWidth() - 180);

        bool posicionRepetida = false;

        for (int i = 0; i < cantidadCreados; i++) {
            if (posicionesX[i] == xElegida && posicionesPiso[i] == pisoElegido) {
                posicionRepetida = true;
            }
        }

        if (!posicionRepetida) {
            posicionesX[cantidadCreados] = xElegida;
            posicionesPiso[cantidadCreados] = pisoElegido;

            ParteDeTren vagon(false, -1, Vector2{ (float)xElegida, pisos[pisoElegido] });
            vagon.SetMostrarNumero(false);

            vagonesMapa.push_back(vagon);

            cantidadCreados++;
        }
    }
}

bool Juego::GetGano() {
    return gano;
}

void Juego::SetGano(bool g) {
    gano = g;
}

bool Juego::GetPerdio() {
    return perdio;
}

void Juego::SetPerdio(bool p) {
    perdio = p;
}