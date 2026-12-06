/**
 * @file Estudiante.h
 * @brief Declaración de la clase Estudiante para el sistema de gestión de matrículas.
 */

#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <iostream>
#include <string>
#include <map>
#include <set>

using namespace std;

/**
 * @class Estudiante
 * @brief Representa a un alumno universitario con un identificador único y su nombre.
 */
class Estudiante {
    private:
        int id;
        string nombre;

    public:
        /**
        * @brief Constructor por defecto. Inicializa el ID a 0 y el nombre vacío.
        */
        Estudiante();

        /**
        * @brief Constructor con parámetros.
        * @param id Identificador único del estudiante.
        * @param nombre Nombre completo del estudiante.
        */
        Estudiante(int id, const string& nombre);

        /**
        * @brief Obtiene el identificador del estudiante.
        * @return Entero con el ID del estudiante.
        */
        int getId() const;

        /**
        * @brief Obtiene el nombre del estudiante.
        * @return Cadena de texto con el nombre del estudiante.
        */
        string getNombre() const;

        /**
        * @brief Modifica el nombre del estudiante.
        * @param nombre Nuevo nombre a asignar.
        */
        void setNombre(const string& nombre);

        /**
        * @brief Muestra por pantalla los datos del estudiante.
        */
        void mostrar() const;

        /**
        * @brief Sobrecarga del operador 'menor que' para ordenar estudiantes por su ID.
        * @param otro Estudiante con el que se compara.
        * @return true si el ID de este estudiante es menor que el del otro; false en caso contrario.
        */
        bool operator<(const Estudiante& otro) const;
};

#endif 
