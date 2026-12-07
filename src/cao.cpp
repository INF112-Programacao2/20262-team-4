#include "cao.hpp"
#include <iostream>

// o construtor repassa os dados comuns para Animal
Cao::Cao(int codigo, std::string nome, std::string raca, int idade,
         std::string porte, std::string genero, std::string caracteristicaPrincipal,
         std::string status, bool adestrado)
    : Animal(codigo, nome, raca, idade, porte, genero, caracteristicaPrincipal, status) {
    setAdestrado(adestrado);
}

Cao::~Cao() {}

std::string Cao::getEspecie() const {
    return "Cao";
}

bool Cao::getAdestrado() const {
    return adestrado;
}

void Cao::setAdestrado(bool adestrado) {
    this->adestrado = adestrado;
}

void Cao::fornecerDados() const {
    Animal::fornecerDados(); // imprime os dados comuns a todo Animal
    std::cout << "Adestrado: " << (adestrado ? "Sim" : "Nao") << "\n" // imprime o que é especifico a Cao
              << "-----------------------" << std::endl;
}