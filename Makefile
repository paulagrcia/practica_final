CXX = g++
CXXFLAGS = -Wall -g -I./include

# Regla principal: el ejecutable
bin/matriculas: obj/main.o obj/Estudiante.o
	$(CXX) -o bin/matriculas obj/main.o obj/Estudiante.o

# Cada .o se crea a partir de su .cpp
obj/main.o: src/main.cpp
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o obj/main.o

obj/Estudiante.o: src/Estudiante.cpp include/Estudiante.h
	$(CXX) $(CXXFLAGS) -c src/Estudiante.cpp -o obj/Estudiante.o

# Limpieza antes de entregar
clean:
	rm -f bin/matriculas obj/*.o