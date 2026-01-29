# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Asignatura: Computabilidad y Algoritmia
# Curso: 2º
# Autor: Oskar Jesús Pérez Hernández
# Correo: alu0101706047@ull.edu.es
# Fecha: 20/09/2025
# Archivo: Makefile

# CONFIGURACIÓN - Solo cambiar estas líneas para cada proyecto
TARGET_EXEC := wordle_art

# Configuración del compilador
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g

# Buscar automáticamente archivos fuente en directorio actual
SRCS := $(wildcard *.cpp *.cc)
OBJS := $(SRCS:.cpp=.o)
OBJS := $(OBJS:.cc=.o)

# Buscar archivos de cabecera para dependencias
HEADERS := $(wildcard *.h *.hpp)

# Regla principal: crear ejecutable
$(TARGET_EXEC): $(OBJS)
	$(CXX) $(OBJS) -o $@

# Regla para compilar archivos .cpp
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regla para compilar archivos .cc  
%.o: %.cc $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Reglas especiales
.PHONY: all clean debug help

# Regla por defecto
all: $(TARGET_EXEC)

# Compilación con más información de debug
debug: CXXFLAGS += -DDEBUG -O0
debug: clean $(TARGET_EXEC)

# Limpiar archivos generados
clean:
	rm -f $(OBJS) $(TARGET_EXEC)

# Mostrar ayuda
help:
	@echo "Uso del Makefile:"
	@echo "  make        - Compilar el programa"
	@echo "  make debug  - Compilar con debug activado"
	@echo "  make clean  - Eliminar archivos de compilación"
	@echo "  make help   - Mostrar esta ayuda"
