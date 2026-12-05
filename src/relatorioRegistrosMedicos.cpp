#include "relatorioRegistrosMedicos.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

// Gera o relatorio de todos os registros medicos
void RelatorioRegistrosMedicos::gerar(std::ofstream& saida) const{
    std::ifstream historico("Historico_Registro_Medico.txt");

    if(!historico.is_open())
        throw std::runtime_error("Erro ao abrir historico de Registros Medicos");

    std::string linha;
    bool encontrou = false;

    saida << "========== RELATORIO DE REGISTROS MEDICOS ==========" << std::endl;

    // Le e escreve todos os registros medicos
    while(std::getline(historico, linha)){
        saida << linha << std::endl;
        encontrou = true;
    }

    historico.close();

    if(!encontrou)
        saida << "Nenhum registro medico encontrado." << std::endl;
}
