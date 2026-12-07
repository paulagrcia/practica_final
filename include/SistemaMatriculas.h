
#ifndef SISTEMAMATRICULAS_H
#define SISTEMAMATRICULAS_H



#include<map>
#include<set>
#include<string>
#include "Estudiante.h"
#include "Asignatura.h"
#include "Expediente.h"
#include "Historial.h" // añadido para que funcione la clase extra Historial

using namespace std;

/**
 * @brief Gestiona los estudiantes, las asignaturas y las matrículas
 */

class SistemaMatriculas{

    private:
        map<int, Estudiante> estudiantes; //{ID,estudiante}
        set<Asignatura> asignaturas; //asignaturas sin repetir
        map<string,set<int>> matriculas; //{asignatura, [Ids de los estudiantes]}
        Expediente expediente; //expediente de todos los estudiantes
        Historial historial;

    public:
        //Estudiantes

        /**
         * @brief Da de alta un estudiante nuevo en el sistema
         * @param id Identificador del estudiante
         * @param nombre Nombre del estudiante
         */
        void altaEstudiante(int id, const string& nombre);

        /**
         * @brief Da de baja un estudiante en el sistema identificandolo por su id
         * @param id Identificador del estudiante
         * 
         */
        void bajaEstudiante(int id);


        /**
         * @brief Muestra el historial de operaciones realizadas en el sistema
         */

        void mostrarHistorial() const; // es lo que hace que muestre por pantalla 

        

        /**
         * @brief Crea una nueva asignatura en el sistema
         * @param asignatura Nombre de la asignatura
         * @param creditos Número de créditos de la asignatura
         * @param curso Curso al que pertenece la asignatura
         */
        void crearAsignatura(const string& asignatura, int creditos, int curso);

        /**
         * @brief Elimina una asignatura del sistema
         * @param asignatura Nombre de la asignatura
         */
        void eliminarAsignatura(const string& asignatura);




        //Matrículas

        /**
         * @brief Matricula a un estudiante en una asignatura
         * @param id Identificador del estudiante
         * @param asignatura Nombre de la asignatura
         */
        void matricular(int id, const string& asignatura);

        /**
         * @brief Desmatricula a un estudiante de una asignatura
         * @param id Identificador del estudiante
         * @param asignatura Nombre de la asignatura
         */
        void desmatricular(int id, const string& asignatura);



        
        //Consultas

        /**
        * @brief Lista los estudiantes del sistema ordenados por su identificador
        */
        void listarEstudiantes() const; //solo leen datos, no modifica, por eso el const
       
        /**
        * @brief Lista las asignaturas del sistema
        */
        
        void listarAsignaturas() const;

        /**
        * @brief Consulta las asignaturas de un estudiante
        * @param id Identificador del estudiante
        */
        
        void consultarAsignaturas(int id) const;


        /**
        * @brief Pone la nota de un estudiante en una asignatura en la que está matriculado.
        *        Si ya tenía nota, se sobrescribe. La nota debe estar entre 0 y 10    
        * @param id Identificador del estudiante    
        * @param asignatura Nombre de la asignatura
        * @param nota Nota a asignar
        */
        void ponerNota(int id, const string& asignatura, double nota);

        /**
        * @brief Muestra el expediente de un estudiante: sus datos, sus notas y la nota media
        * @param id Identificador del estudiante
        */
        void mostrarExpediente(int id) const;


        /**
         * @brief Carga los estudiantes desde un fichero con el formato "ID;Nombre" en cada línea
         * @param nombreArchivo Ruta del archivo
         */
        void cargarEstudiantes(const string& nombreArchivo);

        /**
         * @brief Carga las asignaturas desde un fichero con el formato "Nombre;Créditos;Curso" en cada línea
         * @param nombreArchivo Ruta del archivo
         */
        void cargarAsignaturas(const string& nombreArchivo);


        /**
         * @brief Devuelve los estudiantes del sistema (solo lectura)
         * @return Referencia constante al map de estudiantes
         */
        const map<int, Estudiante>& getEstudiantes() const { 
            return estudiantes; 
        }

        /**
         * @brief Devuelve las asignaturas del sistema (solo lectura)
         * @return Referencia constante al set de asignaturas
         */
        const set<Asignatura>& getAsignaturas() const { 
            return asignaturas;
        }

        /**
         * @brief Devuelve las matrículas del sistema (solo lectura)
         * @return Referencia constante al map de matrículas
         */
        const map<string, set<int>>& getMatriculas() const { 
            return matriculas; 
        }

    
};
#endif