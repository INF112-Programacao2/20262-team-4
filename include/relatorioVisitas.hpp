#ifndef RELATORIOVISITAS_HPP
#define RELATORIOVISITAS_HPP
#include "relatorio.hpp"
#include "abrigo.hpp"

//relatorio de todas as visitas agendadas
class RelatorioVisitas : public Relatorio{
private:
    const Abrigo& _abrigo;
public:
    RelatorioVisitas(const Abrigo& abrigo);
    //sobrescreve gerar() da classe Relatorio
    void gerar(std::ofstream& saida) const override;
};

#endif