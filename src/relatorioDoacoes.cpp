#include "relatorioDoacoes.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

// Gera o relatorio de todas as doacoes
void RelatorioDoacoes::gerar(std::ofstream& saida) const{
    std::ifstream historico("Historico_Doacoes.txt");

    if(!historico.is_open())
        throw std::runtime_error("Erro ao abrir historico de doacoes");

    std::string linha;
    bool encontrou = false;

    // Le e escreve todas as informacoes do historico
    while(std::getline(historico, linha)){
        saida << linha << std::endl;
        encontrou = true;
    }

    historico.close();

    if(!encontrou){
        saida << "Nenhuma doacao registrada." << std::endl;
        return;
    }

    // Abre novamente o historico para calcular o total arrecadado
    std::ifstream leitura("Historico_Doacoes.txt");

    if(!leitura.is_open())
        throw std::runtime_error("Erro ao abrir historico de doacoes");

    std::string palavra;
    double valorLido;
    double total = 0;

    // Procura os valores das doacoes monetarias
    while(leitura >> palavra){
        if(palavra == "VALOR:"){
            leitura >> valorLido;
            total += valorLido;
        }
    }

    leitura.close();

    saida << "\nTotal arrecadado em dinheiro: R$ " << total << std::endl;
}
