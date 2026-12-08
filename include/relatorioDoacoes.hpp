#ifndef RELATORIODOACOES_HPP
#define RELATORIODOACOES_HPP
#include "relatorio.hpp"
#include "abrigo.hpp"

// Gera um relatorio com as doacoes registradas no historico
class RelatorioDoacoes : public Relatorio{
private:
    const Abrigo& abrigo;
public:
    RelatorioDoacoes(const Abrigo& abrigo);
    void gerar(std::ofstream& saida) const override;
};

#endif
