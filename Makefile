CXX = g++
CXXFLAGS = -Wall -g -I./include

# El ejecutable
bin/matriculas: obj/main.o obj/Estudiante.o obj/Asignatura.o obj/Expediente.o obj/SistemaMatriculas.o obj/FiltroCurso.o obj/Historial.o
	$(CXX) -o bin/matriculas obj/main.o obj/Estudiante.o obj/Asignatura.o obj/Expediente.o obj/SistemaMatriculas.o obj/FiltroCurso.o obj/Historial.o

# Cada .o se crea a partir de su .cpp
obj/main.o: src/main.cpp include/SistemaMatriculas.h include/Estudiante.h include/Asignatura.h include/Expediente.h include/FiltroCurso.h include/Historial.h
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o obj/main.o 

obj/Estudiante.o: src/Estudiante.cpp include/Estudiante.h
	$(CXX) $(CXXFLAGS) -c src/Estudiante.cpp -o obj/Estudiante.o

obj/Asignatura.o: src/Asignatura.cpp include/Asignatura.h
	$(CXX) $(CXXFLAGS) -c src/Asignatura.cpp -o obj/Asignatura.o

obj/Expediente.o: src/Expediente.cpp include/Expediente.h
	$(CXX) $(CXXFLAGS) -c src/Expediente.cpp -o obj/Expediente.o

obj/SistemaMatriculas.o: src/SistemaMatriculas.cpp include/SistemaMatriculas.h include/Estudiante.h include/Asignatura.h include/Expediente.h include/Historial.h
	$(CXX) $(CXXFLAGS) -c src/SistemaMatriculas.cpp -o obj/SistemaMatriculas.o

obj/FiltroCurso.o: src/FiltroCurso.cpp include/FiltroCurso.h include/SistemaMatriculas.h
	$(CXX) $(CXXFLAGS) -c src/FiltroCurso.cpp -o obj/FiltroCurso.o

obj/Historial.o: src/Historial.cpp include/Historial.h
	$(CXX) $(CXXFLAGS) -c src/Historial.cpp -o obj/Historial.o


# Limpieza antes de entregar
clean:
	rm -f bin/matriculas obj/*.o
