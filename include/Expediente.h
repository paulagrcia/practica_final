/**
 * @file Expediente.h
 * @brief Declaración de la clase Expediente para el sistema de gestión de matrículas.
 */

#ifndef EXPEDIENTE_H
#define EXPEDIENTE_H

#include<iostream>
#include<string>
#include<list>


using namespace std;

/** 
 * @brief Estructura que representa una calificación de un estudiante 
*/

struct Calificacion{
    int id;
    string asignatura;
    double nota;
};

/**
 * @brief Representa el expediente académico de los estudiantes, guarda las notas de todos los estudiantes
 */

class Expediente {
    private:
        list<Calificacion> calificaciones;

    public:
        /**
         * @brief Se le pone la nota de la asignatura a un estudiante. Si ya tenia nota en esa asignatura, se sobreescribe
         * @param id ID del estudiante
         * @param asignatura Nombre de la asignatura
         * @param nota Nota a asignar
         */
        void ponerNota(int id, const string& asignatura, double nota);

        /**
         * @brief Muestra por pantalla las notas de un estudiante y su nota media
         * @param id ID del estudiante
         */
        void mostrarNotas(int id) const;
        /**
         * @brief Borra las notas de un estudiante del expediente al darlo de baja
         * @param id ID del estudiante
         */
        void borrarEstudiante(int id);
        
};

#endif