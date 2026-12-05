#ifndef RELATORIOANIMAIS_HPP
#define RELATORIOANIMAIS_HPP
#include "relatorio.hpp"
#include "abrigo.hpp"

//relatorio de todos os animais cadastrados no abrigo
class RelatorioAnimais : public Relatorio{
private:
    const Abrigo& _abrigo;
public:
    RelatorioAnimais(const Abrigo& abrigo);
    virtual void gerar(std::ofstream& out) const override;
};

#endif