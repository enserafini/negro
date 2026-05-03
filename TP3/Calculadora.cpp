#include "Calculadora.h"

Calculadora::Calculadora() {
    activa = false;
    finalizada = false;
    acertada = false;

    a = 0;
    b = 0;
    resultadoCorrecto = 0;
    operador = '+';

    respuesta = "";

    tiempoInicio = 0;
    tiempoLimite = 10;
}

void Calculadora::Abrir() {
    activa = true;
    finalizada = false;
    acertada = false;
    respuesta = "";

    tiempoInicio = GetTime();
    tiempoLimite = 10;

    a = GetRandomValue(10, 50);
    b = GetRandomValue(1, 30);

    int tipoOperacion = GetRandomValue(0, 1);

    if (tipoOperacion == 0) {
        operador = '+';
        resultadoCorrecto = a + b;
    }
    else {
        operador = '-';

        if (b > a) {
            int aux = a;
            a = b;
            b = aux;
        }

        resultadoCorrecto = a - b;
    }
}

void Calculadora::Actualizar() {
    if (!activa) {
        return;
    }

    float tiempoActual = GetTime();
    float tiempoPasado = tiempoActual - tiempoInicio;

    if (tiempoPasado >= tiempoLimite) {
        activa = false;
        finalizada = true;
        acertada = false;
        return;
    }

    int tecla = GetCharPressed();

    while (tecla > 0) {
        if (tecla >= '0' && tecla <= '9') {
            if (respuesta.size() < 6) {
                respuesta += (char)tecla;
            }
        }

        tecla = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE)) {
        BorrarDigito();
    }

    if (IsKeyPressed(KEY_ENTER)) {
        EnviarRespuesta();
    }

    Vector2 mouse = GetMousePosition();

    int inicioX = 330;
    int inicioY = 270;
    int anchoBoton = 80;
    int altoBoton = 60;
    int separacion = 10;

    int numeros[3][3] = {
        {7, 8, 9},
        {4, 5, 6},
        {1, 2, 3}
    };

    for (int fila = 0; fila < 3; fila++) {
        for (int columna = 0; columna < 3; columna++) {
            Rectangle boton = {
                (float)(inicioX + columna * (anchoBoton + separacion)),
                (float)(inicioY + fila * (altoBoton + separacion)),
                (float)anchoBoton,
                (float)altoBoton
            };

            if (CheckCollisionPointRec(mouse, boton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                AgregarDigito(numeros[fila][columna]);
            }
        }
    }

    Rectangle botonCero = { 330, 480, 80, 60 };
    Rectangle botonBorrar = { 420, 480, 80, 60 };
    Rectangle botonOk = { 510, 480, 170, 60 };

    if (CheckCollisionPointRec(mouse, botonCero) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        AgregarDigito(0);
    }

    if (CheckCollisionPointRec(mouse, botonBorrar) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        BorrarDigito();
    }

    if (CheckCollisionPointRec(mouse, botonOk) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        EnviarRespuesta();
    }
}

void Calculadora::Dibujar() {
    if (!activa) {
        return;
    }

    DrawRectangle(180, 90, 640, 540, Fade(BLACK, 0.75f));
    DrawRectangleLines(180, 90, 640, 540, SKYBLUE);

    float tiempoRestante = tiempoLimite - (GetTime() - tiempoInicio);

    if (tiempoRestante < 0) {
        tiempoRestante = 0;
    }

    DrawText("Resuelve la operacion:", 240, 130, 25, WHITE);
    DrawText(TextFormat("Tiempo: %.0f", tiempoRestante), 240, 170, 22, YELLOW);

    DrawText(TextFormat("%i %c %i = ?", a, operador, b), 240, 220, 35, WHITE);
    DrawText(TextFormat("Respuesta: %s", respuesta.c_str()), 240, 570, 25, GREEN);

    int inicioX = 330;
    int inicioY = 270;
    int anchoBoton = 80;
    int altoBoton = 60;
    int separacion = 10;

    int numeros[3][3] = {
        {7, 8, 9},
        {4, 5, 6},
        {1, 2, 3}
    };

    for (int fila = 0; fila < 3; fila++) {
        for (int columna = 0; columna < 3; columna++) {
            Rectangle boton = {
                (float)(inicioX + columna * (anchoBoton + separacion)),
                (float)(inicioY + fila * (altoBoton + separacion)),
                (float)anchoBoton,
                (float)altoBoton
            };

            DrawRectangleRec(boton, SKYBLUE);
            DrawRectangleLinesEx(boton, 3, DARKBLUE);
            DrawText(TextFormat("%i", numeros[fila][columna]), boton.x + 30, boton.y + 18, 30, BLACK);
        }
    }

    Rectangle botonCero = { 330, 480, 80, 60 };
    Rectangle botonBorrar = { 420, 480, 80, 60 };
    Rectangle botonOk = { 510, 480, 170, 60 };

    DrawRectangleRec(botonCero, SKYBLUE);
    DrawRectangleLinesEx(botonCero, 3, DARKBLUE);
    DrawText("0", botonCero.x + 30, botonCero.y + 18, 30, BLACK);

    DrawRectangleRec(botonBorrar, RED);
    DrawRectangleLinesEx(botonBorrar, 3, DARKBLUE);
    DrawText("<", botonBorrar.x + 30, botonBorrar.y + 18, 30, WHITE);

    DrawRectangleRec(botonOk, GREEN);
    DrawRectangleLinesEx(botonOk, 3, DARKBLUE);
    DrawText("OK", botonOk.x + 60, botonOk.y + 18, 30, BLACK);
}

void Calculadora::EnviarRespuesta() {
    if (respuesta == "") {
        return;
    }

    int valor = stoi(respuesta);

    acertada = (valor == resultadoCorrecto);
    activa = false;
    finalizada = true;
}

void Calculadora::AgregarDigito(int digito) {
    if (respuesta.size() < 6) {
        respuesta += TextFormat("%i", digito);
    }
}

void Calculadora::BorrarDigito() {
    if (!respuesta.empty()) {
        respuesta.pop_back();
    }
}

bool Calculadora::EstaActiva() {
    return activa;
}

bool Calculadora::HayResultado() {
    return finalizada;
}

bool Calculadora::FueAcertada() {
    return acertada;
}

int Calculadora::GetResultadoCorrecto() {
    return resultadoCorrecto;
}

void Calculadora::CerrarResultado() {
    finalizada = false;
}