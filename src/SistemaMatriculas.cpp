/**
- @file SistemaMatriculas.cpp
- @brief Implementación de los métodos de la clase SistemaMatriculas.
 */

#include <fstream>

#include "SistemaMatriculas.h"

void SistemaMatriculas::altaEstudiante(int id, const string& nombre){
    // Compruebo si el estudiante ya existe
    if(estudiantes.find(id)!=estudiantes.end()){
        cout << "Error: ya existe un estudiante con el ID " << id << endl;
        return;
    }

    // Inserto el nuevo estudiante usando su ID como clave en el map
    estudiantes[id]=Estudiante(id, nombre);
    historial.registrar("Alta estudiante: " + nombre + " (ID " + to_string(id) + ")"); // registra la operacion en el extra 
}

void SistemaMatriculas::bajaEstudiante(int id){
    map<int, Estudiante>::iterator itEst=estudiantes.find(id);
    if(itEst==estudiantes.end()){
        cout << "Error: no existe ningún estudiante con el ID " << id << endl;
        return;
    }

    // Elimino al estudiante de todas las asignaturas en las que esté matriculado
    for(map<string, set<int>>::iterator it=matriculas.begin(); it!=matriculas.end(); ++it){
        it->second.erase(id);
    }

    // Borro sus notas del expediente y lo elimino del mapa de estudiantes
    expediente.borrarEstudiante(id);
    estudiantes.erase(itEst);
    historial.registrar("Baja estudiante con ID " + to_string(id)); // muestra en el historial el borrado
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
    // Creo su entrada vacía en el mapa de matrículas para poder matricular alumnos luego
    matriculas[asignatura]=set<int>();
    historial.registrar("Nueva asignatura: " + asignatura);
}

void SistemaMatriculas::eliminarAsignatura(const string& asignatura){
    // Creo una asignatura temporal porque el operator< solo compara por el nombre
    Asignatura a(asignatura, 0, 0);
    set<Asignatura>::iterator it=asignaturas.find(a);
    if(it==asignaturas.end()){
        cout << "Error: no existe la asignatura " << asignatura << endl;
        return;
    }

    asignaturas.erase(it);
    matriculas.erase(asignatura); // también borro todas las matrículas de esa asignatura
    historial.registrar("Asignatura eliminada: " + asignatura);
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

    // Compruebo que no esté ya matriculado para evitar duplicados
    if(it->second.find(id)!=it->second.end()){
        cout << "Error: el estudiante ya está matriculado en " << asignatura << endl;
        return;
    }

    it->second.insert(id);
    historial.registrar("Matrícula: estudiante " + to_string(id) + " en " + asignatura);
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
    historial.registrar("Desmatrícula: estudiante " + to_string(id) + " de " + asignatura);
}

void SistemaMatriculas::listarEstudiantes() const{
    if(estudiantes.empty()){
        cout << "No hay estudiantes registrados" << endl;
        return;
    }

    // Al usar map, ya salen ordenados por ID automáticamente
    for(map<int, Estudiante>::const_iterator it=estudiantes.begin(); it!=estudiantes.end(); ++it){
        it->second.mostrar();
    }
}

void SistemaMatriculas::listarAsignaturas() const{
    if(asignaturas.empty()){
        cout << "No hay asignaturas registradas" << endl;
        return;
    }

    // Al usar set con operator<, se muestran ordenadas alfabéticamente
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
    // Recorro el mapa de matrículas buscando en qué asignaturas aparece el ID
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

    // Solo se puede poner nota si el alumno está matriculado en la asignatura
    if(it->second.find(id)==it->second.end()){
        cout << "Error: el estudiante no está matriculado en " << asignatura << endl;
        return;
    }

    expediente.ponerNota(id, asignatura, nota);
    historial.registrar("Nota puesta: estudiante " + to_string(id) + " en " + asignatura);
}

void SistemaMatriculas::mostrarExpediente(int id) const{
    map<int, Estudiante>::const_iterator it=estudiantes.find(id);
    if(it==estudiantes.end()){
        cout << "Error: no existe ningún estudiante con el ID " << id << endl;
        return;
    }

    // Muestro primero los datos del estudiante y luego sus notas del expediente
    it->second.mostrar();
    expediente.mostrarNotas(id);
}
void SistemaMatriculas::mostrarHistorial() const{
    historial.mostrarHistorial();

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
    while(getline(archivo, asignatura, ';')){ // leo el nombre hasta el primer ;
        getline(archivo, creditosTexto, ';'); // leo los créditos hasta el segundo ;
        getline(archivo, cursoTexto); // leo el curso hasta el final de la línea
        crearAsignatura(asignatura, stoi(creditosTexto), stoi(cursoTexto)); // paso créditos y curso a int
    }
    archivo.close();
}