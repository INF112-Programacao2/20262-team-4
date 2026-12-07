#ifndef CAO_HPP
#define CAO_HPP

#include "animal.hpp"

// subclasse Cao: herda publicamente de Animal 
// e acrescenta um atributo especifico 
class Cao : public Animal {
    private:
        bool adestrado; // indica se o cao ja foi adestrado

    public:
        Cao(int codigo, std::string nome, std::string raca, int idade,
            std::string porte, std::string genero, std::string caracteristicaPrincipal,
            std::string status, bool adestrado);
        ~Cao() override;

        std::string getEspecie() const override;

        bool getAdestrado() const;
        void setAdestrado(bool adestrado);

        void fornecerDados() const override;
};

#endif