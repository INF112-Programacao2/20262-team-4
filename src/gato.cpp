#include "gato.hpp"
#include <iostream>

// o construtor repassa os dados para Animal, fixando a especie como "Gato"
Gato::Gato(int codigo, std::string nome, std::string raca, int idade,
           std::string porte, std::string genero, std::string caracteristicaPrincipal,
           std::string status)
    : Animal(codigo, nome, "Gato", raca, idade, porte, genero, caracteristicaPrincipal, status) {}

Gato::~Gato() {}

void Gato::fornecerDados() const {
    Animal::fornecerDados(); // imprime os dados comuns a todo Animal
    std::cout << "-----------------------" << std::endl;
}