#ifndef GATO_HPP
#define GATO_HPP

#include "animal.hpp"

// subclasse Gato: herda publicamente de Animal
class Gato : public Animal {
    public:
        Gato(int codigo, std::string nome, std::string raca, int idade,
             std::string porte, std::string genero, std::string caracteristicaPrincipal,
             std::string status);
        ~Gato();

        void fornecerDados() const override;
};

#endif