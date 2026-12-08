#include "registroMedico.hpp"
#include "excecoes.hpp"
#include <iostream>
#include <stdexcept>

// Inicializa o contador de códigos da classe
int RegistroMedico::codigo = 1;

// Verifica se a descrição do tratamento é válida
void ValidarDescricao(std::string &descricaoTratamento){
    while(true){
        try{
            // Lança uma exceção se a descrição do tratamento for vazia
            if(descricaoTratamento.empty())
                throw DadoInvalidoException("A descricao do tratamento nao pode ser vazia");

            break;
        // Captura a exceção, exibe a mensagem e solicita uma nova descrição do tratamento
        }catch(const DadoInvalidoException &e){
            std::cout << e.what() << std::endl;
            std::cout << "Digite outra descricao: ";
            std::getline(std::cin >> std::ws, descricaoTratamento);
        }
    }
}

// Verifica se a data foi informada
void ValidarDataRegistro(std::string &data){
    while(true){
        try{
            // Lança uma exceção caso a data esteja vazia
            if(data.empty())
                throw DadoInvalidoException("A data nao pode ser vazia!");

            break;
        // Captura a exceção, exibe a mensagem e solicita uma nova data
        }catch(const DadoInvalidoException &e){
            std::cout << e.what() << std::endl;
            std::cout << "Digite outra data: ";
            std::cin >> data;
        }
    }
}

// Construtor da classe RegistroMedico
RegistroMedico::RegistroMedico(int codigoAnimal, std::string descricaoTratamento, std::string data) {
    // Verifica se a descrição e a data são válidas
    ValidarDescricao(descricaoTratamento);
    ValidarDataRegistro(data);

    // Atribui os dados aos atributos da classe
    this->codigoAnimal = codigoAnimal;
    this->descricaoTratamento = descricaoTratamento;
    this->data = data;

    // Atualiza o código
    this->codigoRegistro = codigo++;
}

// Destrutor da classe RegistroMedico
RegistroMedico::~RegistroMedico() {};

int RegistroMedico::getCodigoRegistro() const {
    return codigoRegistro;
}

int RegistroMedico::getCodigoAnimal() const{
    return codigoAnimal;
}

std::string RegistroMedico::getDescricaoTratamento() const {
    return descricaoTratamento;
}

std::string RegistroMedico::getData() const {
    return data;
}
