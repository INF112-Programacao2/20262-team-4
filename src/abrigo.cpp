#include "abrigo.hpp"
#include "excecoes.hpp"
#include <stdexcept>

int Abrigo::buscarPosicaoAnimal(int codigo) const{
    for (int i = 0; i < (int)animais.size(); i++) {
        if (animais[i] != nullptr && animais[i]->getCodigo() == codigo) 
            return i;
    }
    throw std::invalid_argument("Animal nao encontrado.");  
}

int Abrigo::buscarPosicaoVisita(int codigo) const{
    for (int i = 0; i < (int)visitas.size(); i++) {
        if (visitas[i].getCodigo() == codigo)
            return i;
    }
    throw std::invalid_argument("Visita nao encontrada.");
}

void Abrigo::cadastrarGato(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& caracteristica, const std::string& status){
    if (nome.empty()) {
        throw std::invalid_argument("Nome vazio para CAD_GATO.");
    }
    animais.push_back(std::make_unique<Gato>(codigo, nome, raca, idade, porte, caracteristica, status));
}

void Abrigo::cadastrarCao(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& caracteristica, const std::string& status, bool adestrado){
    if (nome.empty()) {
        throw std::invalid_argument("Nome vazio para CAD_CAO.");
    }
    animais.push_back(std::make_unique<Cao>(codigo, nome, raca, idade, porte, caracteristica, status, adestrado));
}

void Abrigo::atualizarStatusAnimal(int codigo, const std::string& novoStatus){
    int pos = buscarPosicaoAnimal(codigo);
    animais[pos]->atualizarStatus(novoStatus);
}

bool Abrigo::estaDisponivelParaAdocao(int codigo) const{
    int pos = buscarPosicaoAnimal(codigo);
    return animais[pos]->estaDisponivelParaAdocao();
}

void Abrigo::atualizarAdestramentoCao(int codigo, bool adestrado){
    int pos = buscarPosicaoAnimal(codigo);
    Cao* cao = dynamic_cast<Cao*>(animais[pos].get());
    if(cao == nullptr)
        throw std::invalid_argument("Animal nao e um cao.");
    cao->setAdestrado(adestrado);
}

std::string Abrigo::getStatusAnimal(int codigo) const{
    int pos = buscarPosicaoAnimal(codigo);
    return animais[pos]->getStatus();
}

std::string Abrigo::agendarVisita(int codigo, const std::string& nome, const std::string& data, const std::string& horario, int codigoAnimal){
    for(const Visita& existente: visitas){
        if(existente.getCodigo() == codigo){
            throw std::invalid_argument("Ja existe uma visita com esse codigo.");
        }
    }
    int pos = buscarPosicaoAnimal(codigoAnimal);
    Animal* animal = animais[pos].get();
    if(!animal->estaDisponivelParaAdocao())
        throw AnimalIndisponivelException(animal->getNome());

    Visita v(codigo, nome, data, horario, nullptr);
    std::string statusTexto = v.getStatusTexto();
    visitas.push_back(v);
    return statusTexto;
}

void Abrigo::confirmarVisita(int codigo){
    int pos = buscarPosicaoVisita(codigo);
    visitas[pos].confirmarAgendamento();
}

void Abrigo::cancelarVisita(int codigo){
    int pos = buscarPosicaoVisita(codigo);
    visitas[pos].cancelarVisita();
}

void Abrigo::realizarVisita(int codigo){
    int pos = buscarPosicaoVisita(codigo);
    visitas[pos].marcarComoRealizada(); 
}

void Abrigo::remarcarVisita(int codigo, const std::string& novaData, const std::string& novoHorario){
    int pos = buscarPosicaoVisita(codigo);
    visitas[pos].remarcar(novaData, novoHorario);
}