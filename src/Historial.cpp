/**
- @file Historial.cpp
- @brief Implementación de la clase Historial
 */

#include "Historial.h"

void Historial::registrar(const string& accion){
    acciones.push(accion);
}

void Historial::mostrarUltima() const{
    if(acciones.empty()){
        cout << "No se ha realizado ninguna operación todavía" << endl;
        return;
    }

    cout << "Última operación: " << acciones.top() << endl;
}

void Historial::mostrarHistorial() const{
    if(acciones.empty()){
        cout << "El historial está vacío" << endl;
        return;
    }

    //Hago una copia de la pila para poder recorrerla sin vaciar la original
    stack<string> aux=acciones;
    cout << "Historial de operaciones (más recientes primero):" << endl;
    while(!aux.empty()){
        cout << "- " << aux.top() << endl;
        aux.pop();
    }
}