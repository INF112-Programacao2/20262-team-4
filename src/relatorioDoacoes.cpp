#include "relatorioDoacoes.hpp"
#include <iomanip>

RelatorioDoacoes::RelatorioDoacoes(const Abrigo& abrigo) : abrigo(abrigo){}

void RelatorioDoacoes::gerar(std::ofstream& saida) const{
    const std::vector<Doacao>& doacoes = abrigo.getDoacoes();

    if(doacoes.empty()){
        saida << "Nenhuma doacao registrada." << std::endl;
        return;
    }

    saida << "========== REGISTRO DE DOACOES ==========" << std::endl;
    double total = 0;

    for(const Doacao& doacao : doacoes){
        saida << "\nCODIGO: " << std::setw(3) << std::setfill('0') << doacao.getCodigoDoacao() << std::setfill(' ') << std::endl;

        if(doacao.isMonetaria()){
            saida << "TIPO: MONETARIA" << std::endl;
            saida << "VALOR: R$ " << doacao.getValor() << std::endl;
            total += doacao.getValor();
        }else{
            saida << "TIPO: MATERIAL" << std::endl;
            saida << "ITEM: " << doacao.getItem() << std::endl;
            saida << "QUANTIDADE: " << doacao.getQuantidade() << std::endl;
        }
        saida << "DATA: " << doacao.getData() << std::endl;
    }

    saida << "\nTotal arrecadado em dinheiro: R$ " << total << std::endl;
    saida << "Total de doacoes: " << doacoes.size() << std::endl;
}

