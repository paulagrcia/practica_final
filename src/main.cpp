/**
 * @file main.cpp
 * @brief Programa principal: menú interactivo del sistema de matrículas
 */
#include <iostream>
#include <string>
#include "SistemaMatriculas.h"
#include "FiltroCurso.h"


using namespace std;

/**
* @brief Lee un número decimal del teclado, repitiendo hasta que sea válido
* @param mensaje Texto que se muestra al usuario antes de leer
* @return El número introducido
*/
double leerDecimal(const string& mensaje){
    double valor;
    cout<<mensaje;
    while(!(cin>>valor)){ //mientras no se lea un numero
        cout<<"Error, introduce un número: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(1000,'\n');
    return valor;
}


/**
 * @brief Lee un número entero del teclado, repitiendo hasta que sea válido
 * @param mensaje Texto que se muestra al usuario antes de leer
 * @return El número introducido
 */

int leerEntero(const string& mensaje){
    int valor;
    cout<<mensaje;
    while(!(cin>>valor)){ //mientras no se lea un numero
        cout<<"Error, introduce un número: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(1000,'\n');
    return valor;
}

/**
 * @brief Lee una linea completa de texto del teclado (con espacios)
 * @param mensaje Texto que se muestra al usuario antes de leer
 * @return El texto introducido
 */

string leerTexto(const string& mensaje){
    string texto;
    cout<<mensaje;
    getline(cin,texto);
    return texto;
}

/**
 * @brief Muestra el menú de las distintas operaciones que puede hacer el sistema
 * 
 */

void mostrarMenu(){
    cout<<"SISTEMA DE MATRÍCULAS"<<endl;
    cout<<"1. Alta de estudiante"<<endl;
    cout<<"2. Baja de estudiante"<<endl;
    cout<<"3. Crear Asignatura"<<endl;
    cout<<"4. Eliminar Asignatura"<<endl;
    cout<<"5. Matricular estudiante"<<endl;
    cout<<"6. Desmatricular estudiante"<<endl;
    cout<<"7. Listar estudiantes"<<endl;
    cout<<"8. Listar Asignaturas"<<endl;
    cout<<"9. Consultar Asignaturas de un estudiante"<<endl;
    cout<<"10. Poner nota a un estudiante"<<endl;
    cout<<"11. Mostrar expediente de un estudiante"<<endl;
    cout<<"12. Filtrar asignaturas por curso de un estudiante"<<endl;
    cout <<"13. Ver historial de operaciones" << endl;
    cout<<"0. Salir"<<endl;

    

}

int main(){

    SistemaMatriculas sistema; //creo el sistema
    int opcion;
    FiltroCurso filtro;
    sistema.cargarEstudiantes("data/estudiantes.txt");
    sistema.cargarAsignaturas("data/asignaturas.txt");

    do{
        mostrarMenu(); //muestro el menú con las opciones
        opcion= leerEntero("Elige una opcion: "); //introduzco la opcion que quiero
        
        switch(opcion){
            case 1:{
                int id=leerEntero("ID del estudiante: ");
                string nombre=leerTexto("Nombre: ");
                sistema.altaEstudiante(id,nombre);
                break;
            }
            case 2:{
                int id=leerEntero("ID del estudiante: ");
                sistema.bajaEstudiante(id);
                break;
            }
            case 3:{
                string asignatura=leerTexto("nombre asignatura: ");
                int creditos=leerEntero("creditos: ");
                int curso=leerEntero("curso: ");
                sistema.crearAsignatura(asignatura, creditos, curso);
                break;

            }
            case 4:{
                string asignatura=leerTexto("nombre asignatura: ");
                sistema.eliminarAsignatura(asignatura);
                break;
                
            }
            case 5:{
                int id=leerEntero("ID estudiante: ");
                string asignatura=leerTexto("nombre asignatura: ");
                
                sistema.matricular(id, asignatura);
                break;
            }
            case 6:{
                int id=leerEntero("ID estudiante: ");
                string asignatura=leerTexto("nombre asignatura: ");

                sistema.desmatricular(id,asignatura);
                break;
                
            }
            case 7:{
                sistema.listarEstudiantes();
                break;
                
            }
            case 8:{
                sistema.listarAsignaturas();
                break;
                
            }
            case 9:{
                int id=leerEntero("ID estudiante: ");
                sistema.consultarAsignaturas(id);
                break;
                
            }
            case 10:{
                int id=leerEntero("ID estudiante: ");
                string asignatura=leerTexto("nombre asignatura: ");
                double nota=leerDecimal("nota: ");
                sistema.ponerNota(id,asignatura,nota);
                break;
                
            }
            case 11:{
                int id=leerEntero("ID estudiante: ");
                sistema.mostrarExpediente(id);
                break;
                
            }
            case 12:{
                int id=leerEntero("ID estudiante: ");
                int curso=leerEntero("Curso: ");
                filtro.filtrarPorCurso(id, curso, sistema);
                break;
            }
            case 13:{
                sistema.mostrarHistorial();
                break;
            }
            case 0:{
                cout<<"Saliendo..."<<endl;
                break;
            }
            default:{
                cout<<"Opcion no válida"<<endl;
            }               
        }
    }while(opcion!=0);


    return 0;
}