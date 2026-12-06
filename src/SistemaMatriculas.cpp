/**
* @file SistemaMatriculas.cpp
 * @brief Implementación de los métodos de la clase SistemaMatriculas.
 */

#include <fstream>

#include "SistemaMatriculas.h"

void SistemaMatriculas::altaEstudiante(int id, const string& nombre){
    //Compruebo si el estudiante ya existe
    if(estudiantes.find(id)!=estudiantes.end()){
        cout << "Error: ya existe un estudiante con el ID " << id << endl;
        return;
    }

    estudiantes[id]=Estudiante(id, nombre);
}

void SistemaMatriculas::bajaEstudiante(int id){
    map<int, Estudiante>::iterator itEst=estudiantes.find(id);
    if(itEst==estudiantes.end()){
        cout << "Error: no existe ningún estudiante con el ID " << id << endl;
        return;
    }

    //Elimino al estudiante de todas las asignaturas en las que esté matriculado
    for(map<string, set<int>>::iterator it=matriculas.begin(); it!=matriculas.end(); ++it){
        it->second.erase(id);
    }

    //Borro sus notas del expediente y lo elimino del mapa de estudiantes
    expediente.borrarEstudiante(id);
    estudiantes.erase(itEst);
}

void SistemaMatriculas::crearAsignatura(const string& asignatura, int creditos, int curso){
    if(creditos<=0 || curso<1 || curso>4){
        cout << "Error: créditos o curso no válidos" << endl;
        return;
    }

    Asignatura a(asignatura, creditos, curso);
    if(asignaturas.find(a)!=asignaturas.end()){
        cout << "Error: la asignatura " << asignatura << " ya existe" << endl;
        return;
    }

    asignaturas.insert(a);
    matriculas[asignatura]=set<int>();
}

void SistemaMatriculas::eliminarAsignatura(const string& asignatura){
    Asignatura a(asignatura, 0, 0);
    set<Asignatura>::iterator it=asignaturas.find(a);
    if(it==asignaturas.end()){
        cout << "Error: no existe la asignatura " << asignatura << endl;
        return;
    }

    asignaturas.erase(it);
    matriculas.erase(asignatura);
}

void SistemaMatriculas::matricular(int id, const string& asignatura){
    if(estudiantes.find(id)==estudiantes.end()){
        cout << "Error: no existe ningún estudiante con el ID " << id << endl;
        return;
    }

    map<string, set<int>>::iterator it=matriculas.find(asignatura);
    if(it==matriculas.end()){
        cout << "Error: no existe la asignatura " << asignatura << endl;
        return;
    }

    if(it->second.find(id)!=it->second.end()){
        cout << "Error: el estudiante ya está matriculado en " << asignatura << endl;
        return;
    }

    it->second.insert(id);
}

void SistemaMatriculas::desmatricular(int id, const string& asignatura){
    if(estudiantes.find(id)==estudiantes.end()){
        cout << "Error: no existe ningún estudiante con el ID " << id << endl;
        return;
    }

    map<string, set<int>>::iterator it=matriculas.find(asignatura);
    if(it==matriculas.end()){
        cout << "Error: no existe la asignatura " << asignatura << endl;
        return;
    }

    if(it->second.find(id)==it->second.end()){
        cout << "Error: el estudiante no está matriculado en " << asignatura << endl;
        return;
    }

    it->second.erase(id);
}

void SistemaMatriculas::listarEstudiantes() const{
    if(estudiantes.empty()){
        cout << "No hay estudiantes registrados" << endl;
        return;
    }

    for(map<int, Estudiante>::const_iterator it=estudiantes.begin(); it!=estudiantes.end(); ++it){
        it->second.mostrar();
    }
}

void SistemaMatriculas::listarAsignaturas() const{
    if(asignaturas.empty()){
        cout << "No hay asignaturas registradas" << endl;
        return;
    }

    for(set<Asignatura>::const_iterator it=asignaturas.begin(); it!=asignaturas.end(); ++it){
        it->mostrar();
    }
}

void SistemaMatriculas::consultarAsignaturas(int id) const{
    if(estudiantes.find(id)==estudiantes.end()){
        cout << "Error: no existe ningún estudiante con el ID " << id << endl;
        return;
    }

    bool tiene=false;
    for(map<string, set<int>>::const_iterator it=matriculas.begin(); it!=matriculas.end(); ++it){
        if(it->second.find(id)!=it->second.end()){
            cout << "Asignatura: " << it->first << endl;
            tiene=true;
        }
    }

    if(!tiene){
        cout << "El estudiante con ID " << id << " no está matriculado en ninguna asignatura" << endl;
    }
}

void SistemaMatriculas::ponerNota(int id, const string& asignatura, double nota){
    if(nota<0 || nota>10){
        cout << "Error: la nota debe estar entre 0 y 10" << endl;
        return;
    }

    if(estudiantes.find(id)==estudiantes.end()){
        cout << "Error: no existe ningún estudiante con el ID " << id << endl;
        return;
    }

    map<string, set<int>>::iterator it=matriculas.find(asignatura);
    if(it==matriculas.end()){
        cout << "Error: no existe la asignatura " << asignatura << endl;
        return;
    }

    if(it->second.find(id)==it->second.end()){
        cout << "Error: el estudiante no está matriculado en " << asignatura << endl;
        return;
    }

    expediente.ponerNota(id, asignatura, nota);
}

void SistemaMatriculas::mostrarExpediente(int id) const{
    map<int, Estudiante>::const_iterator it=estudiantes.find(id);
    if(it==estudiantes.end()){
        cout << "Error: no existe ningún estudiante con el ID " << id << endl;
        return;
    }

    it->second.mostrar();
    expediente.mostrarNotas(id);
}

void SistemaMatriculas::cargarEstudiantes(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);

    if(!archivo){
        cout << "Error: no se pudo abrir el archivo " << nombreArchivo << endl;
        return;
    }

    string idTexto, nombre;
    while(getline(archivo, idTexto, ';')){ // con esto se lee hasta ;
        getline(archivo, nombre); // con esto se lee hasta el final de la línea
        altaEstudiante(stoi(idTexto), nombre); // convierto el id a entero y doy de alta al estudiante
    }
    archivo.close();
}

void SistemaMatriculas::cargarAsignaturas(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);

    if(!archivo){
        cout << "Error: no se pudo abrir el archivo " << nombreArchivo << endl;
        return;
    }

    string asignatura, creditosTexto, cursoTexto;
    while(getline(archivo, asignatura, ';')){
        getline(archivo, creditosTexto, ';');
        getline(archivo, cursoTexto);
        crearAsignatura(asignatura, stoi(creditosTexto), stoi(cursoTexto));
    }
    archivo.close();
}