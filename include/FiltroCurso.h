/**
 * @file FiltroCurso.h
 * @brief Módulo para filtrar las asignaturas matriculadas de un estudiante por curso.
 */

#ifndef FILTROCURSO_H
#define FILTROCURSO_H

#include <vector>
#include <iostream>
#include "SistemaMatriculas.h"

using namespace std;

/**
 * @class FiltroCurso
 * @brief Clase encargada de filtrar y mostrar las asignaturas de un alumno en un curso concreto.
 */
 
class FiltroCurso {
public:
    /**
     * @brief Filtra y muestra las asignaturas de un curso en las que está matriculado un alumno.
     * @param id Identificador único del estudiante.
     * @param curso Curso académico a consultar (1-4).
     * @param sistema Referencia constante al sistema principal de matrículas.
     */
    void filtrarPorCurso(int id, int curso, const SistemaMatriculas& sistema) const;
};

#endif 