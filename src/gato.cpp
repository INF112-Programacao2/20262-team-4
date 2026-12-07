#include "gato.hpp"
#include <iostream>

Gato::Gato(int codigo, std::string nome, std::string raca, int idade,
           std::string porte, std::string genero, std::string caracteristicaPrincipal,
           std::string status)
    : Animal(codigo, nome, raca, idade, porte, genero, caracteristicaPrincipal, status) {}

Gato::~Gato() {}

std::string Gato::getEspecie() const {
    return "Gato";
}

void Gato::fornecerDados() const {
    Animal::fornecerDados(); // imprime os dados comuns a todo Animal
    std::cout << "-----------------------" << std::endl;
}