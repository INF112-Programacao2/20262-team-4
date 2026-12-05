#ifndef RELATORIOREGISTROSMEDICOS_HPP
#define RELATORIOREGISTROSMEDICOS_HPP

#include "relatorio.hpp"

// Relatorio de todos os registros medicos
class RelatorioRegistrosMedicos : public Relatorio{
public:
    void gerar(std::ofstream& saida) const override;
};

#endif
