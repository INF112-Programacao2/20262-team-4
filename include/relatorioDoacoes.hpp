#ifndef RELATORIODOACOES_HPP
#define RELATORIODOACOES_HPP
#include "relatorio.hpp"

// Gera um relatorio com as doacoes registradas no historico
class RelatorioDoacoes : public Relatorio{
public:
    void gerar(std::ofstream& saida) const override;
};

#endif
