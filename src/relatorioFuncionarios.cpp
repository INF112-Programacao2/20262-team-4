#include "relatorioFuncionarios.hpp"

RelatorioFuncionarios::RelatorioFuncionarios(const std::vector<std::unique_ptr<Funcionario>>& funcionarios)
    : _funcionarios(funcionarios) {}

void RelatorioFuncionarios::gerar(std::ofstream& out) const{
    //se nao tiver funcionarios
    if(_funcionarios.empty()){
        out << "Nenhum funcionario cadastrado." << std::endl;
        return;
    }

    out << "========== FUNCIONARIOS ==========" << std::endl;
    for(const std::unique_ptr<Funcionario>& f : _funcionarios){
        out << "\nCODIGO: " << f->getCodigo() << std::endl;
        out << "NOME: " << f->getNome() << std::endl;
        out << "ENDERECO: " << f->getEndereco() << std::endl;
        out << "TELEFONE: " << f->getTelefone() << std::endl;
    }
    out << "\nTotal de funcionarios: " << _funcionarios.size() << std::endl;
}