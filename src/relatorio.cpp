#include "relatorio.hpp"

void Relatorio::gerarArquivo(const std::string& nomeArquivo) const {
    std::ofstream saida(nomeArquivo);
    if (!saida.is_open()) {
        throw std::runtime_error("Erro ao criar o arquivo: " + nomeArquivo);
    }
    gerar(saida);
}