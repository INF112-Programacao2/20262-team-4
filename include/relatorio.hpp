#ifndef RELATORIO_HPP
#define RELATORIO_HPP
#include <fstream>
#include <string>

//superclasse abstrata
//cada classe derivada gera relatorios diferentes
class Relatorio{
public:
    virtual ~Relatorio(){}
    //escreve o relatorio no arquivo de saida (headless)
    virtual void gerar(std::ofstream& saida) const = 0;

    //cria o "nomeArquivo" e escreve nele o relatorio (interface grafica)
    void gerarArquivo(const std::string& nomeArquivo) const;
};

#endif