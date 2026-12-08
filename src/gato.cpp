#include "gato.hpp"
#include <iostream>

Gato::Gato(int codigo, std::string nome, std::string raca, int idade,
           std::string porte, std::string genero, std::string caracteristicaPrincipal,
           std::string status, bool conviveComOutrosGatos)
    : Animal(codigo, nome, raca, idade, porte, genero, caracteristicaPrincipal, status) {
    setConviveComOutrosGatos(conviveComOutrosGatos);
}

Gato::~Gato() {}

std::string Gato::getEspecie() const {
    return "Gato";
}

bool Gato::getConviveComOutrosGatos() const {
    return conviveComOutrosGatos;
}

void Gato::setConviveComOutrosGatos(bool convive) {
    this->conviveComOutrosGatos = convive;
}

void Gato::fornecerDados() const {
    Animal::fornecerDados(); // imprime os dados comuns a todo Animal
    std::cout << "Convive com outros gatos: " << (conviveComOutrosGatos ? "Sim" : "Nao") << "\n" // imprime o que e especifico a Gato
              << "-----------------------" << std::endl;
}