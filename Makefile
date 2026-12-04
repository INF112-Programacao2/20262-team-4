FONTES = $(wildcard src/*.cpp)
INCLUDES = -Iinclude

compilar:
	mkdir -p build
	g++ -std=c++11 $(INCLUDES) $(FONTES) -o build/abrigo

run: compilar
	./build/abrigo $(ARGS)

clean:
	rm -rf build

all: compilar

.PHONY: compilar run clean all