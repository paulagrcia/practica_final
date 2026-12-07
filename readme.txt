PRÁCTICA FINAL - SISTEMA DE MATRÍCULAS
Estructuras de Datos - Curso 2026/2027

MIEMBROS DEL EQUIPO
- Paula García Cirre
- Laura Palacios Durillo
- Francisco Javier Granero Muñoz


1. QUÉ SE HA HECHO Y CÓMO

Se ha implementado un sistema de gestión de matrículas con un menú
interactivo por consola. Permite dar de alta y de baja estudiantes, crear
y eliminar asignaturas, matricular y desmatricular, listar estudiantes y
asignaturas, y consultar las asignaturas de un estudiante.

Clases principales:
- Estudiante: ID y nombre de un estudiante.
- Asignatura: nombre, créditos y curso. Define el operator< para
  ordenarlas por nombre.
- SistemaMatriculas: guarda los datos y realiza todas las operaciones.

Parte opcional (módulos añadidos):
- Expediente (list): poner notas a un estudiante en sus asignaturas y
  mostrar su expediente con la nota media.
- FiltroCurso (vector): mostrar las asignaturas de un curso concreto en
  las que está matriculado un estudiante.
- Historial (stack): registrar las operaciones realizadas y mostrarlas de
  la más reciente a la más antigua.

Al arrancar, el programa carga los datos de ejemplo de
data/estudiantes.txt (formato ID;Nombre) y data/asignaturas.txt
(formato Nombre;Créditos;Curso).


2. ESTRUCTURAS DE DATOS Y JUSTIFICACIÓN

- map<int, Estudiante> (SistemaMatriculas): asocia el ID de cada
  estudiante con sus datos. Permite buscar por ID, no admite IDs repetidos
  y mantiene los estudiantes ordenados por ID, así que listarlos ordenados
  es solo recorrerlo.

- set<Asignatura> (SistemaMatriculas): guarda las asignaturas sin
  duplicados y ordenadas. El operator< de Asignatura compara por nombre,
  porque el nombre identifica a cada asignatura, y así se listan en orden
  alfabético.

- map<string, set<int>> (SistemaMatriculas): asocia cada asignatura, por
  su nombre, con los IDs de los estudiantes matriculados. Se accede por
  nombre y el set interno evita matrículas duplicadas.

- list<Calificacion> (Expediente): guarda las notas de todos los
  estudiantes. Añadir al final es O(1) y borrar notas repartidas por la
  lista es O(1) una vez encontradas, sin desplazar el resto. No hace falta
  acceso por posición.

- vector<Asignatura> (FiltroCurso): guarda las asignaturas filtradas por
  curso. [Justificación de Laura]

- stack<string> (Historial): guarda las operaciones realizadas en orden
  LIFO. Como interesa ver primero lo último que se ha hecho, la pila encaja
  directamente: insertar una acción (push) y consultar la última (top) son
  O(1), y para mostrar el historial completo se recorre una copia temporal
  sin vaciar la pila original.

El análisis de eficiencia completo está en doc/eficiencia.txt.


3. COMPILACIÓN Y EJECUCIÓN

Desde la carpeta principal de la práctica:
- make: compila el programa.
- ./bin/matriculas: ejecuta el programa.
- make clean: borra los ficheros objeto y el ejecutable.
- doxygen Doxyfile: genera la documentación en doc/html/index.html.

El programa hay que ejecutarlo desde la carpeta principal
(./bin/matriculas), porque los ficheros de datos se buscan en data/.


4. PRUEBAS

Las pruebas realizadas están descritas en doc/pruebas.txt: matrícula
duplicada, baja de un estudiante con matrículas, consulta de información
inexistente y listados ordenados.


5. PARTICIPACIÓN DE CADA MIEMBRO

- Paula García Cirre:
    - Diseño de SistemaMatriculas.h
    - Menú interactivo y control de errores en main.cpp
    - Makefile
    - Módulo Expediente
    - Pruebas
    - Análisis de eficiencia

- Laura Palacios Durillo:
    - Diseño e implementación de la clase Estudiante (Estudiante.h y
      Estudiante.cpp).
    - Diseño e implementación de la clase Asignatura (Asignatura.h y
      Asignatura.cpp).
    - Diseño e implementación del módulo FiltroCurso (FiltroCurso.h y
      FiltroCurso.cpp) e integración en main.cpp y Makefile.
    - Preparación de ficheros de datos de prueba en data/ y documentación
      Doxygen de sus clases.

- Francisco Javier Granero Muñoz:
    - Implementación de SistemaMatriculas.cpp (gestión de estudiantes,
      asignaturas, matrículas, consultas, notas y carga desde ficheros).
    - Módulo Historial (Historial.h y Historial.cpp) e integración en
      SistemaMatriculas y main.cpp. Del Makefile, solo la parte de su
      módulo: la regla de la clase Historial y su objeto.


6. QUÉ NO FUNCIONA / LIMITACIONES

- Todas las funcionalidades funcionan correctamente según las pruebas
  realizadas.
- Los ficheros de datos no deben tener líneas en blanco.
- El programa debe ejecutarse desde la carpeta principal.
- El historial incluye también las altas hechas al cargar los ficheros de
  datos.


7. USO DE LLM

Paula García Cirre (Claude):
En general, el LLM lo usé para ir guiándome en algunos pasos y para que me
indicara los fallos que iba teniendo mientras desarrollaba poco a poco la
práctica, de manera que fuera un tutor que me ayudara a entenderla
mientras la iba haciendo.

- Makefile: lo escribí yo misma y usé el LLM para que me señalara si tenía
  algún error y para entender la sintaxis.
- SistemaMatriculas.h: de la misma manera, escribí yo misma el código y
  usé el LLM para revisar errores, parámetros y el uso de const string&.
- main.cpp: me ayudó a desarrollar las funciones para leer correctamente
  un entero o un texto con espacios, de cara a los nombres de las
  asignaturas, el ID de los estudiantes, los créditos o el curso.
- Módulo Expediente: me ayudó a entender cuál sería la mejor estructura
  para el diseño de Expediente, mediante una list de calificaciones.

Laura Palacios Durillo (Gemini):
En general, utilicé Gemini como apoyo puntual para resolver dudas de
sintaxis en C++, entender errores del compilador y confirmar la estructura
de datos más adecuada para mi módulo.

- Clases Estudiante y Asignatura (Estudiante.h/.cpp y Asignatura.h/.cpp):
  lo consulté para verificar la sintaxis de la sobrecarga del operator<
  const, el paso por referencia (const string&) y corregir fallos en las
  listas de inicialización.
- Módulo FiltroCurso (FiltroCurso.h/.cpp): me ayudó a confirmar el uso
  de vector<Asignatura> y a recorrer los getters de SistemaMatriculas sin
  romper el encapsulamiento, controlando los casos de error.
- Documentación Doxygen: lo usé para revisar el formato de las etiquetas
  (@file, @brief, @param, @return) en mis cabeceras para generar después
  la documentación en HTML.
- Compilación (main.cpp y Makefile): me sirvió para interpretar errores
  de g++ y comprobar que las reglas de mis clases estaban bien añadidas
  en el Makefile.

Francisco Javier Granero Muñoz (Gemini):
En general, utilicé el LLM como consulta puntual para resolver dudas de
sintaxis con la STL y revisar posibles fallos al juntar las partes del
equipo.

- SistemaMatriculas.cpp: lo usé para consultar el manejo correcto de
  iteradores en map y set, evitar búsquedas repetidas y repasar los casos
  de error (duplicados y datos inexistentes).
- Módulo Historial: me sirvió para contrastar qué estructura de la STL
  encajaba mejor, que al final fue una stack de string. También lo usé
  para tener la idea de qué clase interesante podía añadir al proyecto y,
  por último, para saber en qué partes del código tenía que añadir el
  módulo para que se ejecutara correctamente y funcionara como historial.
