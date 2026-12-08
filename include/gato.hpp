#ifndef GATO_HPP
#define GATO_HPP

#include "animal.hpp"

// subclasse Gato: herda publicamente de Animal
// e acrescenta um atributo especifico
class Gato : public Animal {
    private:
        bool conviveComOutrosGatos; // indica se o gato convive bem com outros gatos

    public:
        Gato(int codigo, std::string nome, std::string raca, int idade,
             std::string porte, std::string genero, std::string caracteristicaPrincipal,
             std::string status, bool conviveComOutrosGatos = false);
        ~Gato();

        std::string getEspecie() const override;

        bool getConviveComOutrosGatos() const;
        void setConviveComOutrosGatos(bool convive);

        void fornecerDados() const override;
};

#endif