#include "gato.hpp"
#include <iostream>

Gato::Gato(int codigo, std::string nome, std::string raca, int idade,
           std::string porte, std::string caracteristicaPrincipal,
           std::string status)
    : Animal(codigo, nome, "Gato", raca, idade, porte, caracteristicaPrincipal, status) {}

Gato::~Gato() {}

void Gato::fornecerDados() const {
    Animal::fornecerDados(); 
    std::cout << "-----------------------" << std::endl;
}