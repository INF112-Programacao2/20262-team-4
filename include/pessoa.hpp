#ifndef PESSOA_HPP
#define PESSOA_HPP

#include <string>
#include <iostream>

class Pessoa {
protected: // 'protected' permite que Funcionario acesse esses atributos diretamente
    std::string nome;
    std::string endereco;
    std::string telefone;
    int codigo;

public:
    // Construtor
    Pessoa(int codigo, std::string nome, std::string endereco, std::string telefone);
    virtual ~Pessoa() {} //destrutor

    void atualizarCadastro(std::string novoNome, std::string novoEndereco, std::string novoTelefone); // Método comum a todas as pessoas
    virtual void exibirMenu() = 0; 

    // Getters
    std::string getNome() const;
    std::string getEndereco() const;
    std::string getTelefone() const;
    int getCodigo() const;
};

#endif