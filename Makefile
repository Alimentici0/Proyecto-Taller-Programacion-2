CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -I.

FUENTES_SRC  = $(wildcard src/*.cpp)
FUENTES_UTIL = $(wildcard utilidades/*.cpp)
FUENTES_PERS = $(wildcard persistencia/*.cpp)
FUENTES_TAL  = $(wildcard taller/*.cpp)
FUENTES_VEH  = $(wildcard vehiculos/*.cpp)
FUENTES_MEC  = $(wildcard mecanicos/*.cpp)
FUENTES_REP  = $(wildcard repuestos/*.cpp)
FUENTES_ORD  = $(wildcard ordenes/*.cpp)

OBJETOS  = $(patsubst src/%.cpp,build/src_%.o,$(FUENTES_SRC)) \
           $(patsubst utilidades/%.cpp,build/util_%.o,$(FUENTES_UTIL)) \
           $(patsubst persistencia/%.cpp,build/pers_%.o,$(FUENTES_PERS)) \
           $(patsubst taller/%.cpp,build/tal_%.o,$(FUENTES_TAL)) \
           $(patsubst vehiculos/%.cpp,build/veh_%.o,$(FUENTES_VEH)) \
           $(patsubst mecanicos/%.cpp,build/mec_%.o,$(FUENTES_MEC)) \
           $(patsubst repuestos/%.cpp,build/rep_%.o,$(FUENTES_REP)) \
           $(patsubst ordenes/%.cpp,build/ord_%.o,$(FUENTES_ORD))
LIB_OBJ  = $(filter-out build/src_main.o,$(OBJETOS))

all: taller_v3

taller_v3: $(OBJETOS)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/src_%.o: src/%.cpp $(wildcard src/*.h) $(wildcard utilidades/*.hpp) $(wildcard persistencia/*.hpp) $(wildcard taller/*.hpp) $(wildcard vehiculos/*.hpp) $(wildcard mecanicos/*.hpp) $(wildcard repuestos/*.hpp) $(wildcard ordenes/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/util_%.o: utilidades/%.cpp utilidades/%.hpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/pers_%.o: persistencia/%.cpp $(wildcard persistencia/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/tal_%.o: taller/%.cpp $(wildcard taller/*.hpp) $(wildcard persistencia/*.hpp) $(wildcard utilidades/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/veh_%.o: vehiculos/%.cpp $(wildcard vehiculos/*.hpp) $(wildcard persistencia/*.hpp) $(wildcard utilidades/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/mec_%.o: mecanicos/%.cpp $(wildcard mecanicos/*.hpp) $(wildcard persistencia/*.hpp) $(wildcard utilidades/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/rep_%.o: repuestos/%.cpp $(wildcard repuestos/*.hpp) $(wildcard persistencia/*.hpp) $(wildcard utilidades/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/ord_%.o: ordenes/%.cpp $(wildcard ordenes/*.hpp) $(wildcard persistencia/*.hpp) $(wildcard utilidades/*.hpp) $(wildcard vehiculos/*.hpp) $(wildcard mecanicos/*.hpp) $(wildcard repuestos/*.hpp)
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
	rm -rf build taller_v3 generar_datos experimento_p1 etapa1_bin

.PHONY: all datos experimento_p1 etapa1 clean
