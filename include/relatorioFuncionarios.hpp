#ifndef RELATORIOFUNCIONARIOS_HPP
#define RELATORIOFUNCIONARIOS_HPP
#include <memory>
#include <vector>
#include "relatorio.hpp"
#include "funcionario.hpp"

//relatorio dos funcionarios cadastrados
class RelatorioFuncionarios : public Relatorio{
private:
    const std::vector<std::unique_ptr<Funcionario>>& _funcionarios;
public:
    RelatorioFuncionarios(const std::vector<std::unique_ptr<Funcionario>>& funcionarios);
    void gerar(std::ofstream& saida) const override;
};

#endif