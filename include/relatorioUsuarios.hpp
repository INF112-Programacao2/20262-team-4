#ifndef RELATORIOUSUARIOS_HPP
#define RELATORIOUSUARIOS_HPP
#include <memory>
#include <vector>
#include "relatorio.hpp"
#include "usuario.hpp"

//relatorio dos usuarios cadastrados
class RelatorioUsuarios : public Relatorio{
private:
    const std::vector<std::unique_ptr<Usuario>>& _usuarios;
public:
    RelatorioUsuarios(const std::vector<std::unique_ptr<Usuario>>& usuarios);
    void gerar(std::ofstream& saida) const override;
};

#endif