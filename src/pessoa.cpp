#include "pessoa.hpp"
#include "excecoes.hpp"

Pessoa::Pessoa(int codigo, std::string nome, std::string endereco, std::string telefone) {
    if (codigo <= 0) {
        throw DadoInvalidoException("Codigo da pessoa deve ser maior que zero.");
    }
    if (nome.empty() || endereco.empty() || telefone.empty()) {
        throw DadoInvalidoException("Nome, endereco e telefone nao podem ser vazios.");
    }
    this->codigo = codigo;
    this->nome = nome;
    this->endereco = endereco;
    this->telefone = telefone;
}

void Pessoa::atualizarCadastro(std::string novoNome, std::string novoEndereco, std::string novoTelefone) {
    if (novoNome.empty() || novoEndereco.empty() || novoTelefone.empty()) { //verificando se cada campo está preenchido
        throw DadoInvalidoException("Nenhum campo do cadastro pode ficar vazio.");
    }
    //se estiver preenchido, atualiza as informações de cadastro
    this->nome = novoNome;
    this->endereco = novoEndereco;
    this->telefone = novoTelefone;
    //sucesso
    std::cout << "Cadastro atualizado com sucesso!\n";
}

std::string Pessoa::getNome() const { return nome; }
std::string Pessoa::getEndereco() const { return endereco; }
std::string Pessoa::getTelefone() const { return telefone; }
int Pessoa::getCodigo() const { return codigo; }