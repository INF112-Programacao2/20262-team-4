#include "abrigo.hpp"
#include "excecoes.hpp"
#include <stdexcept>

//buscas internas, percorrem o vetor para procurar o codigo
//se nao acha, lanca excecao
int Abrigo::buscarPosicaoAnimal(int codigo) const{
    for (int i = 0; i < (int)animais.size(); i++) {
        //confere se o ponteiro nao e nulo antes de usar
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
void Abrigo::cadastrarGato(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& genero, const std::string& caracteristica, const std::string& status, bool conviveComOutrosGatos){
    //impedir de dois animais terem o mesmo codigo
    for (const auto& a : animais)
        if (a->getCodigo() == codigo)
            throw DadoInvalidoException("Ja existe um animal com o codigo " + std::to_string(codigo) + ".");
    //nome obrigatorio
    if (nome.empty()) {
        throw std::invalid_argument("Nome vazio para CAD_GATO.");
    }
    //guarda gato no vetor
    animais.push_back(std::make_unique<Gato>(codigo, nome, raca, idade, porte, genero, caracteristica, status, conviveComOutrosGatos));
}

void Abrigo::cadastrarCao(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& genero, const std::string& caracteristica, const std::string& status, bool adestrado){
    //mesma validacao de codigo que 'gato'
    for (const auto& a : animais)
        if (a->getCodigo() == codigo)
            throw DadoInvalidoException("Ja existe um animal com o codigo " + std::to_string(codigo) + ".");
    if (nome.empty()) {
        throw std::invalid_argument("Nome vazio para CAD_CAO.");
    }
    animais.push_back(std::make_unique<Cao>(codigo, nome, raca, idade, porte, genero, caracteristica, status, adestrado));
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
//conferir conflitos de visita
static void validarSemConflitoVisita(
    const std::vector<Visita>& visitas,
    const std::string& nomeVisitante,
    const Animal* animal,
    const std::string& data,
    const std::string& horario,
    int codigoIgnorado = -1
) {
    for (const Visita& v : visitas) {
        if (v.getCodigo() == codigoIgnorado) continue;

        StatusVisita st = v.getStatus();
        if (st == StatusVisita::CANCELADA || st == StatusVisita::REALIZADA) continue;

        if (v.getDataVisita() == data && v.getHorarioVisita() == horario) {
            if (v.getNomeVisitante() == nomeVisitante) {
                throw DadoInvalidoException("O visitante ja possui uma visita ativa nesse dia e horario.");
            }
            if (animal != nullptr && v.getAnimal() != nullptr &&
                v.getAnimal()->getCodigo() == animal->getCodigo()) {
                throw DadoInvalidoException("Este animal ja possui uma visita ativa nesse dia e horario.");
            }
        }
    }
}

//versao associada a animal
std::string Abrigo::agendarVisita(int codigo, const std::string& nome, const std::string& data, const std::string& horario, int codigoAnimal){
    //verifica se codigo de visita repetiu 
    for(const Visita& v: visitas){
        if(v.getCodigo() == codigo){
            throw std::invalid_argument("Ja existe uma visita com esse codigo.");
        }
    }
    Animal* animal = getAnimal(codigoAnimal);   //lanca excecao se o animal nao existir
    //so permite visitas associadas a animais disponiveis
    if(!animal->estaDisponivelParaAdocao())
        throw std::invalid_argument("Animal '" + animal->getNome() + "' nao disponivel para visita.");
    validarSemConflitoVisita(visitas, nome, animal, data, horario);
    Visita v(codigo, nome, data, horario, animal);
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
    const Visita& atual = visitas[pos];
    validarSemConflitoVisita(visitas, atual.getNomeVisitante(), atual.getAnimal(), novaData, novoHorario, codigo);
    visitas[pos].remarcar(novaData, novoHorario);
}

//----Gestao de adocoes----
int Abrigo::buscarPosicaoAdocao(int codigo) const {
    for (int i = 0; i < (int)adocoes.size(); i++)
        if (adocoes[i].getCodigo() == codigo) return i;
    throw RegistroNaoEncontradoException("Adocao", codigo);
}

//cria a adocao, registra a solicitacao e so entao guarda no vetor
//se qualquer validacao falhar, nada e guardado
void Abrigo::solicitarAdocao(int codigo, Usuario* usuario, int codigoAnimal, const std::string& data) {
    //valida codigo repetido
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

//----Gestao de doacoes e registros medicos----
void Abrigo::registrarDoacao(const Doacao& doacao){
    for(const Doacao& d : doacoes){
        if(d.getCodigoDoacao() == doacao.getCodigoDoacao())
            throw DadoInvalidoException("Ja existe uma doacao com esse codigo.");
    }
    doacoes.push_back(doacao);
}

void Abrigo::registrarRegistroMedico(const RegistroMedico& registro){
    // Garante que o registro esteja associado a um animal cadastrado.
    getAnimal(registro.getCodigoAnimal());

    for(const RegistroMedico& r : registrosMedicos){
        if(r.getCodigoRegistro() == registro.getCodigoRegistro())
            throw DadoInvalidoException("Ja existe um registro medico com esse codigo.");
    }
    registrosMedicos.push_back(registro);
}

const std::vector<Doacao>& Abrigo::getDoacoes() const{
    return doacoes;
}

const std::vector<RegistroMedico>& Abrigo::getRegistrosMedicos() const{
    return registrosMedicos;
}
