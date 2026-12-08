CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -I. -MMD -MP

MODULOS  = utilidades persistencia taller vehiculos mecanicos repuestos ordenes interfaz
FUENTES  = main.cpp $(foreach dir,$(MODULOS),$(wildcard $(dir)/*.cpp))
OBJETOS  = $(patsubst %.cpp,build/%.o,$(FUENTES))
DEPS     = $(OBJETOS:.o=.d)

all: taller_v3

taller_v3: $(OBJETOS)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

experimento_p1: experimentos/experimento_p1.cpp
	$(CXX) $(CXXFLAGS) -o $@ experimentos/experimento_p1.cpp

etapa1: etapa1/main_etapa1.cpp
	$(CXX) $(CXXFLAGS) -o etapa1_bin etapa1/main_etapa1.cpp

clean:
	rm -rf build taller_v3 experimento_p1 etapa1_bin

.PHONY: all experimento_p1 etapa1 clean
