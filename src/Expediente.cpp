/**
 * @file Expediente.cpp
 * @brief Implementación de la clase Expediente
 */

#include "Expediente.h"

void Expediente::ponerNota(int id, const string& asignatura, double nota){
    //1. Se busca la nota si ya existe para sobrescribirla
    for(list<Calificacion>::iterator it=calificaciones.begin(); it!=calificaciones.end(); ++it){
        if(it->id==id && it->asignatura==asignatura){
            it->nota=nota;
            return;
        }
    }


    //2. Si no existe, se añade una nueva calificación
    Calificacion c;
    c.id=id;
    c.asignatura=asignatura;
    c.nota=nota;
    calificaciones.push_back(c);

}
   
void Expediente::mostrarNotas(int id) const{
    double suma=0;
    int cont=0;
    //Recorro la lista de calificaciones y muestro las que tengan el id del estudiante
    for(list<Calificacion>::const_iterator it=calificaciones.begin(); it!=calificaciones.end(); ++it){
        if(it->id==id){
            cout << "Asignatura: " << it->asignatura << ", Nota: " << it->nota << endl;
            suma+=it->nota;
            cont++;
        }
    }
    //Si no hay notas, se muestra un mensaje
    if(cont==0){
        cout << "No hay notas para el estudiante con ID: " << id << endl;
    } else {
        cout << "Nota media: " << (suma/cont) << endl;
    }
}

void Expediente::borrarEstudiante(int id){
    //Recorro la lista de calificaciones y borro todas las que tengan el id del estudiante
    list<Calificacion>::iterator it=calificaciones.begin();
    while(it!=calificaciones.end()){
        if(it->id==id){
            it=calificaciones.erase(it); //borro la calificacion y paso a la siguiente
        } else { 
            ++it;
        }
    }
}