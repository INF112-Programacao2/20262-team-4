#include <iostream>
#include <exception>
#include <stdexcept>
#include <fstream>
#include <string>
#include "excecoes.hpp"
#include "headless.hpp"

int main(int argc, char* argv[]){
    try{
        //**MENU INTERATIVO**
        if(argc==1){
            std::cout << "Modo interativo em construcao." << std::endl;
            return 0;
        }
        
        //**MODO HEADLESS**
        if(argc==4 && std::string(argv[1])=="--headless"){
            std::ifstream entrada(argv[2]);
            if(!entrada.is_open()){
                throw std::runtime_error("Erro ao abrir o arquivo de entrada.");
            }
            std::ofstream saida(argv[3]);
            if(!saida.is_open()){
                throw std::runtime_error("Erro ao abrir o arquivo de saida.");
            }
            Headless::executar(entrada, saida);
            entrada.close();
            saida.close();
            return 0;
        }
        throw std::invalid_argument("Uso: ./abrigo ou ./abrigo --headless <entrada> <saida>");
    } catch (const std::exception& e){
        std::cerr << e.what() << std::endl;
        return 1;
    }


    return 0;
}