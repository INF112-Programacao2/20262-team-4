#include "relatorioUsuarios.hpp"

RelatorioUsuarios::RelatorioUsuarios(const std::vector<std::unique_ptr<Usuario>>& usuarios)
    : _usuarios(usuarios) {}

void RelatorioUsuarios::gerar(std::ofstream& out) const{
    //se nao tiver usuarios
    if(_usuarios.empty()){
        out << "Nenhum usuario cadastrado." << std::endl;
        return;
    }

    out << "========== USUARIOS ==========" << std::endl;
    for(const std::unique_ptr<Usuario>& u : _usuarios){
        out << "\nCODIGO: " << u->getCodigo() << std::endl;
        out << "NOME: " << u->getNome() << std::endl;
        out << "ENDERECO: " << u->getEndereco() << std::endl;
        out << "TELEFONE: " << u->getTelefone() << std::endl;
    }
    out << "\nTotal de usuarios: " << _usuarios.size() << std::endl;
}