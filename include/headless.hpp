#ifndef HEADLESS_HPP
#define HEADLESS_HPP
#include <fstream>

//le comandos de um arquivo de entrada e escreve as respostas em um arquivo de saida
class Headless{
public:
    static void executar(std::ifstream& entrada, std::ofstream& saida);
};

#endif