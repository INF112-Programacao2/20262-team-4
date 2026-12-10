#include "registroMedico.hpp"
#include "excecoes.hpp"
#include <iostream>
#include <stdexcept>
#include <ctime>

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

// Verifica se a data existe no calendario
static bool DataMedicaValida(const std::string& data){
    if(data.size() != 10 || data[2] != '/' || data[5] != '/')
        return false;

    for(int i = 0; i < 10; i++){
        if(i != 2 && i != 5 && (data[i] < '0' || data[i] > '9'))
            return false;
    }

    int dia = std::stoi(data.substr(0, 2));
    int mes = std::stoi(data.substr(3, 2));
    int ano = std::stoi(data.substr(6, 4));

    if(ano < 1 || mes < 1 || mes > 12 || dia < 1)
        return false;

    int maximo;

    if(mes == 2){
        bool bissexto = (ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0;
        maximo = bissexto ? 29 : 28;
    }
    else if(mes == 4 || mes == 6 || mes == 9 || mes == 11)
        maximo = 30;
    else
        maximo = 31;

    return dia <= maximo;
}

// Verifica se a data informada esta no futuro
static bool DataMedicaFutura(const std::string& data){
    int dia = std::stoi(data.substr(0, 2));
    int mes = std::stoi(data.substr(3, 2));
    int ano = std::stoi(data.substr(6, 4));

    std::time_t agora = std::time(nullptr);
    std::tm* hoje = std::localtime(&agora);

    int anoHoje = hoje->tm_year + 1900;
    int mesHoje = hoje->tm_mon + 1;
    int diaHoje = hoje->tm_mday;

    if(ano > anoHoje)
        return true;

    if(ano == anoHoje && mes > mesHoje)
        return true;

    if(ano == anoHoje && mes == mesHoje && dia > diaHoje)
        return true;

    return false;
}

// Valida a data do registro medico
void RegistroMedico::ValidarData(std::string &data){
    while(true){
        try{
            if(!DataMedicaValida(data))
                throw DadoInvalidoException("Data invalida. Use o formato dd/mm/aaaa.");

            if(DataMedicaFutura(data))
                throw DadoInvalidoException("A data do registro medico nao pode ser futura.");

            break;
        }
        catch(const DadoInvalidoException &e){
            std::cout << e.what() << std::endl;
            std::cout << "Digite outra data: ";
            std::getline(std::cin >> std::ws, data);
        }
    }
}

// Construtor da classe RegistroMedico
RegistroMedico::RegistroMedico(int codigoAnimal, std::string descricaoTratamento, std::string data) {
    // Verifica se a descrição e a data são válidas
    ValidarDescricao(descricaoTratamento);
    ValidarData(data);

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
