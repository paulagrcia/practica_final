/**
 * @file Historial.h
 * @brief Declaración de la clase Historial para registrar las operaciones del sistema.
 */

#ifndef HISTORIAL_H
#define HISTORIAL_H

#include <iostream>
#include <string>
#include <stack>

using namespace std;

/**
 * @brief Guarda el historial de acciones realizadas en el sistema de matrículas
 */
class Historial {
    private:
        stack<string> acciones;

    public:
        /**
        * @brief Añade una nueva acción al historial
        * @param accion Descripción de la operación realizada
        */
        void registrar(const string& accion);

        /**
        * @brief Muestra la última operación realizada
        */
        void mostrarUltima() const;

        /**
        * @brief Muestra todas las operaciones desde la más reciente a la más antigua
        */
        void mostrarHistorial() const;
};

#endif