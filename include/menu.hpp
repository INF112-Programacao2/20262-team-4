#ifndef MENU_HPP
#define MENU_HPP

#include <memory>
#include <vector>
#include "pessoa.hpp"
#include "usuario.hpp"
#include "funcionario.hpp"
#include "abrigo.hpp"
#include "adocao.hpp"

//interface interativa do sistema 
class Menu {
private:
    std::vector<std::unique_ptr<Usuario>> usuarios;
    std::vector<std::unique_ptr<Funcionario>> funcionarios;

    Abrigo abrigo;                  // dados do sistema
    std::vector<Adocao> adocoes;    // solicitacoes de adocao
    int proximaVisita = 1;
    int proximaAdocao = 1;

    void rodarSessao(Pessoa& pessoa);
    void listarAnimais() const;
    void menuRelatorios() const;
    Adocao& buscarAdocao(int codigo);

public:
    Menu() = default;
    ~Menu() = default;
    void executar();

    //Usuario e Funcionario chamam o conjunto
    // de opcoes correto dentro de executarOpcao() (polimorfismo)
    void opcoesUsuario(Usuario& u, int opcao);
    void opcoesFuncionario(Funcionario& f, int opcao);
};

#endif