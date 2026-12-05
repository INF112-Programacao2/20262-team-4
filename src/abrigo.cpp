#include "abrigo.hpp"
#include "excecoes.hpp"
#include <stdexcept>

//buscas internas, percorrem o vetor para procurar o codigo
//se nao acha, lanca excecao
int Abrigo::buscarPosicaoAnimal(int codigo) const{
    for (int i = 0; i < (int)animais.size(); i++) {
        if (animais[i] != nullptr && animais[i]->getCodigo() == codigo) 
            return i;
    }
    throw RegistroNaoEncontradoException("Animal", codigo);  
}

int Abrigo::buscarPosicaoVisita(int codigo) const{
    for (int i = 0; i < (int)visitas.size(); i++) {
        if (visitas[i].getCodigo() == codigo)
            return i;
    }
    throw RegistroNaoEncontradoException("Visita", codigo);
}

//----Gestao de animais----
void Abrigo::cadastrarGato(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& caracteristica, const std::string& status){
    //impedir de dois animais terem o mesmo codigo
    for (const auto& a : animais)
        if (a->getCodigo() == codigo)
            throw DadoInvalidoException("Ja existe um animal com o codigo " + std::to_string(codigo) + ".");
    if (nome.empty()) {
        throw std::invalid_argument("Nome vazio para CAD_GATO.");
    }
    animais.push_back(std::make_unique<Gato>(codigo, nome, raca, idade, porte, caracteristica, status));
}

void Abrigo::cadastrarCao(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& caracteristica, const std::string& status, bool adestrado){
    for (const auto& a : animais)
        if (a->getCodigo() == codigo)
            throw DadoInvalidoException("Ja existe um animal com o codigo " + std::to_string(codigo) + ".");
    if (nome.empty()) {
        throw std::invalid_argument("Nome vazio para CAD_CAO.");
    }
    animais.push_back(std::make_unique<Cao>(codigo, nome, raca, idade, porte, caracteristica, status, adestrado));
}

//devolve o ponteiro do animal
Animal* Abrigo::getAnimal(int codigo) const { 
    return animais[buscarPosicaoAnimal(codigo)].get(); 
}

void Abrigo::atualizarStatusAnimal(int codigo, const std::string& novoStatus){
    int pos = buscarPosicaoAnimal(codigo);
    //Animal valida se o status e permitido
    animais[pos]->atualizarStatus(novoStatus);
}

bool Abrigo::estaDisponivelParaAdocao(int codigo) const{
    int pos = buscarPosicaoAnimal(codigo);
    return animais[pos]->estaDisponivelParaAdocao();
}

void Abrigo::atualizarAdestramentoCao(int codigo, bool adestrado){
    int pos = buscarPosicaoAnimal(codigo);
    //devolve nullptr se for gato
    Cao* cao = dynamic_cast<Cao*>(animais[pos].get());
    if(cao == nullptr)
        throw std::invalid_argument("Animal nao e um cao.");
    cao->setAdestrado(adestrado);
}

std::string Abrigo::getStatusAnimal(int codigo) const{
    int pos = buscarPosicaoAnimal(codigo);
    return animais[pos]->getStatus();
}

//----Gestao de visitas----
//versao associada a animal
std::string Abrigo::agendarVisita(int codigo, const std::string& nome, const std::string& data, const std::string& horario, int codigoAnimal){
    //verifica se codigo de visita repetiu 
    for(const Visita& v: visitas){
        if(v.getCodigo() == codigo){
            throw std::invalid_argument("Ja existe uma visita com esse codigo.");
        }
    }
    Animal* animal = getAnimal(codigoAnimal);   //lanca excecao se o animal nao existir
    if(!animal->estaDisponivelParaAdocao())
        throw AnimalIndisponivelException(animal->getNome());

    Visita v(codigo, nome, data, horario, animal);
    visitas.push_back(v);
    return v.getStatusTexto();
}

//versao sem animal(visita geral)
std::string Abrigo::agendarVisita(int codigo, const std::string& nome, const std::string& data, const std::string& horario){
    for (const Visita& v : visitas)
        if (v.getCodigo() == codigo) 
            throw std::invalid_argument("Ja existe uma visita com esse codigo.");
    Visita v(codigo, nome, data, horario, nullptr);
    visitas.push_back(v);
    return v.getStatusTexto();
}


//funcoes para localizar visita e delegar para Visita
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

//----Gestao de adocoes----
int Abrigo::buscarPosicaoAdocao(int codigo) const {
    for (int i = 0; i < (int)adocoes.size(); i++)
        if (adocoes[i].getCodigo() == codigo) return i;
    throw RegistroNaoEncontradoException("Adocao", codigo);
}

//guarda uma copia da adocao ja registrada
void Abrigo::registrarAdocao(const Adocao& adocao) {
    for (const Adocao& a : adocoes)
        if (a.getCodigo() == adocao.getCodigo()) throw DadoInvalidoException("Ja existe uma adocao com esse codigo.");
    adocoes.push_back(adocao);
}

void Abrigo::solicitarAdocao(int codigo, Usuario* usuario, int codigoAnimal, const std::string& data) {
    for (const Adocao& a : adocoes)
        if (a.getCodigo() == codigo)
            throw DadoInvalidoException("Ja existe uma adocao com o codigo " + std::to_string(codigo) + ".");
    Animal* animal = getAnimal(codigoAnimal);
    Adocao nova(codigo);
    nova.registrarSolicitacao(usuario, animal, data);

    adocoes.push_back(nova);

}

//avaliar/cancelar altera a adocao guardada
Adocao& Abrigo::getAdocao(int codigo) { 
    return adocoes[buscarPosicaoAdocao(codigo)]; 
}

//----Geradores de codigo----
//geram o proximo codigo livre para animal/visita/adocao
//evita digitar codigo manualmente
int Abrigo::proximoCodigoAnimal() const {
    int maior = 0;
    for (const auto& a : animais) 
        if (a->getCodigo() > maior) 
            maior = a->getCodigo();
    return maior + 1;
}

int Abrigo::proximoCodigoVisita() const {
    int maior = 0;
    for (const Visita& v : visitas)
        if (v.getCodigo() > maior) maior = v.getCodigo();
    return maior + 1;
}

int Abrigo::proximoCodigoAdocao() const {
    int maior = 0;
    for (const Adocao& a : adocoes)
        if (a.getCodigo() > maior) maior = a.getCodigo();
    return maior + 1;
}

//----Leitura para listagens----
//evita copiar o vetor e impede de modificar a lista
const std::vector<std::unique_ptr<Animal>>& Abrigo::getAnimais() const { 
    return animais; 
}
const std::vector<Visita>& Abrigo::getVisitas() const { 
    return visitas; 
}
const std::vector<Adocao>& Abrigo::getAdocoes() const { 
    return adocoes; 
}