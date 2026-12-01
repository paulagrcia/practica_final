/**
 * @file Estudiante.cpp
 * @brief Implementación de los métodos de la clase Estudiante.
 */

#include "Estudiante.h"

Estudiante::Estudiante() : id(0), nombre("") {}

Estudiante::Estudiante(int id, const string& nombre) : id(id), nombre(nombre) {}

int Estudiante::getId() const {
    return id;
}

string Estudiante::getNombre() const {
    return nombre;
}

void Estudiante::setNombre(const string& nombre) {
    this->nombre = nombre;
}

void Estudiante::mostrar() const {
    cout << "ID: " << id << " | Nombre: " << nombre << endl;
}

bool Estudiante::operator<(const Estudiante& otro) const {
    return this->id < otro.id;
}