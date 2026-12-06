/**
 * @file FiltroCurso.cpp
 * @brief Implementación del módulo FiltroCurso.
 */

#include "FiltroCurso.h"

void FiltroCurso::filtrarPorCurso(int id, int curso, const SistemaMatriculas& sistema) const {
    // Busca al estudiante por su ID
    auto itEst = sistema.getEstudiantes().find(id);
    if (itEst == sistema.getEstudiantes().end()) {
        cout << "Error: No existe ningun estudiante con ID " << id << "." << endl;
        return;
    }

    // Vector para guardar las asignaturas que coincidan con el curso
    vector<Asignatura> filtradas;

    // Recorre todas las asignaturas del mapa de matrículas
    for (const auto& par : sistema.getMatriculas()) {
        // Comprueba si el alumno está en el set de esta asignatura
        if (par.second.find(id) != par.second.end()) {
            // Busca la asignatura en el catálogo para comprobar su curso
            auto itAsig = sistema.getAsignaturas().find(Asignatura(par.first, 0, 0));
            if (itAsig != sistema.getAsignaturas().end() && itAsig->getCurso() == curso) {
                filtradas.push_back(*itAsig);
            }
        }
    }

    // Muestra las asignaturas encontradas por pantalla
    cout << "Asignaturas de " << curso << "o curso de " << itEst->second.getNombre() << ":" << endl;
    if (filtradas.empty()) {
        cout << "Ninguna asignatura encontrada." << endl;
        return;
    }

    for (const auto& asig : filtradas) {
        asig.mostrar();
    }
}