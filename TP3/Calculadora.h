#pragma once
#include "raylib.h"
#include <string>

using namespace std;

class Calculadora {
private:
    bool activa;
    bool finalizada;
    bool acertada;

    int a;
    int b;
    int resultadoCorrecto;
    char operador;

    string respuesta;

    float tiempoInicio;
    float tiempoLimite;

public:
    Calculadora();

    void Abrir();
    void Actualizar();
    void Dibujar();

    void EnviarRespuesta();
    void AgregarDigito(int digito);
    void BorrarDigito();

    bool EstaActiva();
    bool HayResultado();
    bool FueAcertada();

    int GetResultadoCorrecto();

    void CerrarResultado();
};