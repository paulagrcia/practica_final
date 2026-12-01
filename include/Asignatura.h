/**
 * @file Asignatura.h
 * @brief Declaración de la clase Asignatura para el sistema de gestión de matrículas.
 */

#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include <string>
#include <iostream>
#include <set>
#include <map>

using namespace std;

/**
 * @class Asignatura
 * @brief Representa una materia universitaria identificada por su nombre.
 */
class Asignatura {
private:
    string asignatura; 
    int creditos;  
    int curso;  

public:
    /**
     * @brief Constructor por defecto. Inicializa el nombre vacío, créditos a 0 y curso a 0.
     */
    Asignatura();

    /**
     * @brief Constructor con parámetros.
     * @param asignatura Nombre único de la asignatura.
     * @param creditos Número de créditos de la asignatura.
     * @param curso Curso académico de la asignatura.
     */
    Asignatura(const string& asignatura, int creditos, int curso);

    /**
     * @brief Obtiene el nombre de la asignatura.
     * @return Cadena de texto con el nombre.
     */
    string getAsignatura() const;

    /**
     * @brief Obtiene el número de créditos de la asignatura.
     * @return Entero con los créditos.
     */
    int getCreditos() const;

    /**
     * @brief Obtiene el curso académico de la asignatura.
     * @return Entero con el curso (1-4).
     */
    int getCurso() const;

    /**
     * @brief Modifica el número de créditos de la asignatura.
     * @param creditos Nuevo valor de créditos.
     */
    void setCreditos(int creditos);

    /**
     * @brief Modifica el curso académico de la asignatura.
     * @param curso Nuevo curso a asignar.
     */
    void setCurso(int curso);

    /**
     * @brief Muestra por consola la información de la asignatura.
     */
    void mostrar() const;

    /**
     * @brief Sobrecarga del operador 'menor que' para ordenar asignaturas alfabéticamente por nombre.
     * @param otra Asignatura con el que comparar.
     * @return true si el nombre de esta asignatura es lexicográficamente menor que el de otra.
     */
    bool operator<(const Asignatura& otra) const;
};

#endif