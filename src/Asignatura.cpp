/**
 * @file Asignatura.cpp
 * @brief Implementación de los métodos de la clase Asignatura.
 */

#include "Asignatura.h"

Asignatura::Asignatura() : asignatura(""), creditos(0), curso(0) {}

Asignatura::Asignatura(const string& asignatura, int creditos, int curso) : asignatura(asignatura), creditos(creditos), curso(curso) {}

string Asignatura::getAsignatura() const {
    return asignatura;
}

int Asignatura::getCreditos() const {
    return creditos;
}

int Asignatura::getCurso() const {
    return curso;
}

void Asignatura::setCreditos(int creditos) {
    this->creditos = creditos;
}

void Asignatura::setCurso(int curso) {
    this->curso = curso;
}

void Asignatura::mostrar() const {
    cout << "Asignatura: " << asignatura << " (" << creditos << " créditos, " << curso << "º curso)" << endl;
}

bool Asignatura::operator<(const Asignatura& otra) const {
    return this->asignatura < otra.asignatura;
}