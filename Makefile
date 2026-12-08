CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -I.

FUENTES_SRC  = $(wildcard src/*.cpp)
FUENTES_UTIL = $(wildcard utilidades/*.cpp)
FUENTES_PERS = $(wildcard persistencia/*.cpp)
FUENTES_VEH  = $(wildcard vehiculos/*.cpp)
OBJETOS  = $(patsubst src/%.cpp,build/src_%.o,$(FUENTES_SRC)) \
           $(patsubst utilidades/%.cpp,build/util_%.o,$(FUENTES_UTIL)) \
           $(patsubst persistencia/%.cpp,build/pers_%.o,$(FUENTES_PERS)) \
           $(patsubst vehiculos/%.cpp,build/veh_%.o,$(FUENTES_VEH))
LIB_OBJ  = $(filter-out build/src_main.o,$(OBJETOS))

all: taller

taller: $(OBJETOS)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/src_%.o: src/%.cpp $(wildcard src/*.h) $(wildcard utilidades/*.hpp) $(wildcard persistencia/*.hpp) $(wildcard vehiculos/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/util_%.o: utilidades/%.cpp utilidades/%.hpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/pers_%.o: persistencia/%.cpp $(wildcard persistencia/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/veh_%.o: vehiculos/%.cpp $(wildcard vehiculos/*.hpp) $(wildcard persistencia/*.hpp) $(wildcard utilidades/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

generar_datos: herramientas/generar_datos.cpp $(LIB_OBJ)
	$(CXX) $(CXXFLAGS) -Isrc -o $@ $^

datos: generar_datos
	./generar_datos

experimento_p1: experimentos/experimento_p1.cpp
	$(CXX) $(CXXFLAGS) -o $@ experimentos/experimento_p1.cpp

etapa1: etapa1/main_etapa1.cpp
	$(CXX) $(CXXFLAGS) -o etapa1_bin etapa1/main_etapa1.cpp

clean:
	rm -rf build taller generar_datos experimento_p1 etapa1_bin

.PHONY: all datos experimento_p1 etapa1 clean
