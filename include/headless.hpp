#ifndef HEADLESS_HPP
#define HEADLESS_HPP
#include <fstream>

class Headless{
public:
    static void executar(std::ifstream& entrada, std::ofstream& saida);
};

#endif