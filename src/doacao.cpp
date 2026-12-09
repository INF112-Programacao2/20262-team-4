#include "doacao.hpp"
#include "excecoes.hpp"
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <ctime>

int Doacao::codigo = 1;

// Verifica se a data esta no formato padrao e e valida
static bool dataValida(const std::string& d){
    // Checa o formato (dd/mm/aaaa)
    if(d.size() != 10 || d[2] != '/' || d[5] != '/')
        return false;

    // Checa se so tem digitos (ignora as "/")
    for(int i = 0; i < 10; i++){
        if(i != 2 && i != 5 && (d[i] < '0' || d[i] > '9'))
            return false;
    }

    // Converte para numero
    int dia = std::stoi(d.substr(0, 2));
    int mes = std::stoi(d.substr(3, 2));
    int ano = std::stoi(d.substr(6, 4));

    // Limites gerais
    if(ano < 1 || mes < 1 || mes > 12 || dia < 1)
        return false;

    // Confere os dias do mes
    int maximo;
    if(mes == 2){
        bool bissexto = (ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0;
        maximo = bissexto ? 29 : 28;
    }else if(mes == 4 || mes == 6 || mes == 9 || mes == 11)
        maximo = 30;
    else
        maximo = 31;

    return dia <= maximo;
}

// Verifica se a data informada corresponde ao dia atual
static bool dataEhHoje(const std::string& d){
    int dia = std::stoi(d.substr(0, 2));
    int mes = std::stoi(d.substr(3, 2));
    int ano = std::stoi(d.substr(6, 4));

    std::time_t agora = std::time(nullptr);
    std::tm* hoje = std::localtime(&agora);

    int anoHoje = hoje->tm_year + 1900;
    int mesHoje = hoje->tm_mon + 1;
    int diaHoje = hoje->tm_mday;

    return ano == anoHoje && mes == mesHoje && dia == diaHoje;
}

// Verifica se a data da doacao e valida e corresponde ao dia atual
void ValidarData(std::string &data){
    while(true){
        try{
            if(!dataValida(data))
                throw DadoInvalidoException("Data invalida. Use o formato dd/mm/aaaa.");

            if(!dataEhHoje(data))
                throw DadoInvalidoException("A data deve corresponder ao dia em que a doacao esta sendo realizada.");

            break;
        }catch(const DadoInvalidoException &e){
            std::cout << e.what() << std::endl;
            std::cout << "Digite outra data: ";
            std::cin >> data;
        }
    }
}

// Verifica se o valor da doação é válido
void Doacao::ValidarValor(double &valor){
    while(true){
        try{
            if(!(std::cin >> valor))
                throw DadoInvalidoException("Valor invalido.");

            if(valor <= 0)
                throw DadoInvalidoException("O valor deve ser maior que zero.");

            break;
        }
        catch(const DadoInvalidoException& e){
            std::cout << e.what() << std::endl;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Digite novamente: ";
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
    while(quantidade <= 0){
        std::cout << "A quantidade deve ser maior que zero. Digite novamente: ";
        std::cin >> quantidade;

        if(std::cin.fail()){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            quantidade = 0;
            std::cout << "Quantidade invalida. ";
        }
    }
}

// Construtor para doações monetárias
Doacao::Doacao(double valor, std::string data) {
    // Verifica se o valor e data inseridos são válidos
    if(valor <= 0)
        throw DadoInvalidoException("O valor deve ser maior que zero.");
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
