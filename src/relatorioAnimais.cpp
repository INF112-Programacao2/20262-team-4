#include "relatorioAnimais.hpp"

RelatorioAnimais::RelatorioAnimais(const Abrigo& abrigo) : _abrigo(abrigo){}

void RelatorioAnimais::gerar(std::ofstream& out) const{
    const std::vector<std::unique_ptr<Animal>>& animais = _abrigo.getAnimais();

    //se nao tiver animais
    if(animais.empty()){
        out << "Nenhum animal cadastrado." << std::endl;
        return;
    }

    out << "========== ANIMAIS CADASTRADOS ==========" << std::endl;
    //escreve os dados de cada animal
    for(unsigned int i = 0; i < animais.size(); i++){
        out << "\nCODIGO: " << animais[i]->getCodigo() << std::endl;
        out << "NOME: " << animais[i]->getNome() << std::endl;
        out << "ESPECIE: " << animais[i]->getEspecie() << std::endl;
        out << "GENERO: " << animais[i]->getGenero() << std::endl;
        out << "RACA: " << animais[i]->getRaca() << std::endl;
        out << "IDADE: " << animais[i]->getIdade() << std::endl;
        out << "PORTE: " << animais[i]->getPorte() << std::endl;
        out << "STATUS: " << animais[i]->getStatus() << std::endl;

        //atributo especifico de Gato 
        const Gato* gato = dynamic_cast<const Gato*>(animais[i].get());
        if(gato != nullptr){
            out << "CONVIVE COM OUTROS GATOS: " << (gato->getConviveComOutrosGatos() ? "Sim" : "Nao") << std::endl;
        }

        //atributo especifico de Cao
        const Cao* cao = dynamic_cast<const Cao*>(animais[i].get());
        if(cao != nullptr){
            out << "ADESTRADO: " << (cao->getAdestrado() ? "Sim" : "Nao") << std::endl;
        }
    }
    
    out << "\nTotal de animais: " << animais.size() << std::endl;
}