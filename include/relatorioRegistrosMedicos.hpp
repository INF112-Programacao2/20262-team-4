#ifndef RELATORIOREGISTROSMEDICOS_HPP
#define RELATORIOREGISTROSMEDICOS_HPP
#include "relatorio.hpp"
#include "abrigo.hpp"

// Relatorio de todos os registros medicos
class RelatorioRegistrosMedicos : public Relatorio{
private:
    const Abrigo& abrigo;
public:
    RelatorioRegistrosMedicos(const Abrigo& abrigo);
    void gerar(std::ofstream& saida) const override;
};

#endif
