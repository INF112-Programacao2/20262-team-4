#include "doacao.hpp"
#include "excecoes.hpp"
#include <iostream>
#include <stdexcept>
#include <iomanip>

int Doacao::codigo = 1;

// Verifica se o valor da doação é válido
void ValidarValor(double &valor){
    while(true){
        std::cin >> valor;

        if(std::cin.fail()){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Valor invalido. Digite novamente: ";
        }
        else if(valor <= 0){
            std::cout << "O valor deve ser maior que zero. Digite novamente: ";
        }
        else{
            break;
        }
    }
}

// Verifica se a data da doação foi informada
void ValidarData(std::string &data){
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

// Verifica se o item da doação foi informado
void ValidarItem(std::string &item){
    while(true){
        try{
            // Lança uma exceção caso o item esteja vazio
            if(item.empty())
                throw DadoInvalidoException("O item nao pode ser vazio!");

            break;
        // Captura a exceção, exibe a mensagem e solicita um novo item
        }catch(const DadoInvalidoException &e){
            std::cout << e.what() << std::endl;
            std::cout << "Digite outro item: ";
            std::getline(std::cin >> std::ws, item);
        }
    }
}

// Verifica se a quantidade de itens doados é válida
void ValidarQuantidade(int &quantidade){
    while(true){
        std::cin >> quantidade;

        if(std::cin.fail()){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Quantidade invalida. Digite novamente: ";
        }
        else if(quantidade <= 0){
            std::cout << "A quantidade deve ser maior que zero. Digite novamente: ";
        }
        else{
            break;
        }
    }
}

// Construtor para doações monetárias
Doacao::Doacao(double valor, std::string data) {
    // Verifica se o valor e data inseridos são válidos
    ValidarValor(valor);
    ValidarData(data);

    // Atribui os dados validados aos atributos da classe
    this->valor = valor;
    this->data = data;
    // Inicializa os atributos que não serão utilizados nesta doação
    this->item = "";
    this->quantidade = 0;

    this->monetaria = true;

    // Atualiza o código
    this->codigoDoacao = codigo++;
}

// Construtor para doações materiais
Doacao::Doacao(std::string item, int quantidade, std::string data) {
    // Verifica se o item, a quantidade e a data informados são válidos
    ValidarItem(item);
    ValidarQuantidade(quantidade);
    ValidarData(data);

    // Atribui os dados validados aos atributos da classe
    this->item = item;
    this->quantidade = quantidade;
    this->data = data;
    // Inicializa o atributo que não será utilizado nesta doação
    this->valor = 0;

    this->monetaria = false;

    // Atualiza o código
    this->codigoDoacao = codigo++;
}

// Destrutor da classe Doacao
Doacao::~Doacao() {};

int Doacao::getCodigoDoacao() const {
    return codigoDoacao;
}

double Doacao::getValor() const {
    return valor;
}

std::string Doacao::getData() const {
    return data;
}

std::string Doacao::getItem() const {
    return item;
}

int Doacao::getQuantidade() const {
    return quantidade;
}

// Emite um recibo com as informações da doação
void Doacao::EmitirRecibo(std::ostream& saida) const{
    // Escreve o cabeçalho do recibo
    saida <<  std::endl << "------- RECIBO DA DOACAO -------" << std::endl;
    saida << "CODIGO: " << std::setw(3) << std::setfill('0') << codigoDoacao << std::setfill(' ') << std::endl;

    // Escreve as informações de acordo com o tipo da doação
    if(monetaria){
        saida << "TIPO: MONETARIA" << std::endl;
        saida << "VALOR: R$ " << valor << std::endl;
    }else{
        saida << "TIPO: MATERIAL" << std::endl;
        saida << "ITEM: " << item << std::endl;
        saida << "QUANTIDADE: " << quantidade << std::endl;
    }

    saida << "DATA: " << data << std::endl;
    saida << "--------------------------------" << std::endl;
}

bool Doacao::isMonetaria() const{
    return monetaria;
}