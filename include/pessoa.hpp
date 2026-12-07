#ifndef PESSOA_HPP
#define PESSOA_HPP

#include <string>
#include <iostream>

class Menu; 

class Pessoa {
protected: // 'protected' permite que Funcionario acesse esses atributos diretamente
    std::string nome;
    std::string endereco;
    std::string telefone;
    int codigo;

public:
    // construtor
    Pessoa(int codigo, std::string nome, std::string endereco, std::string telefone);
    virtual ~Pessoa() {} //destrutor

    void atualizarCadastro(std::string novoNome, std::string novoEndereco, std::string novoTelefone); // Método comum a todas as pessoas
    virtual void exibirMenu() = 0; 
    // cada tipo de pessoa decide qual conjunto de opcoes do Menu executar
    virtual void executarOpcao(int opcao, Menu& menu) = 0;

    // getters
    std::string getNome() const;
    std::string getEndereco() const;
    std::string getTelefone() const;
    int getCodigo() const;
};

#endif