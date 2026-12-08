#include "adocao.hpp"
#include "animal.hpp"
#include "funcionario.hpp"
#include "excecoes.hpp"
#include <stdexcept>

// cria adocao so com o codigo. Os demais atributos ainda não existem e sao preenchidos em outros metodos. 
// ponteiros comecam com nullptr para nao guardar lixo de memoria. As strings já comecam vazias, entao nao é necessario atribuir um valor no construtor.
Adocao::Adocao(int codigo) : _codigo(codigo), _status("Nao registrado"), _solicitante(nullptr), 
                            _avaliador(nullptr), _animal(nullptr) {}

// guarda quem solicitou, qual animal, data da solicitacao e muda o status do processo de adocao para pendente
// todas as validacoes vem antes de qualquer alteracoes: se alguma lancar excecao, a adocao
// e o animal continuam como estavam antes
void Adocao::registrarSolicitacao(Usuario* usuario, Animal* animal, std::string data){
    if(usuario==nullptr)
        throw std::invalid_argument("Usuario nao pode ser nulo.");
    if(animal==nullptr)
        throw std::invalid_argument("Animal nao pode ser nulo.");
    if(data.empty())
        throw std::invalid_argument("Data da solicitacao nao pode ser vazia.");
    if(_status!= "Nao registrado") // "nao é possível registrar a solicitação de uma adocao com o status 'Nao resgistrado'""
        throw AdocaoOperacaoInvalidaException("registrar a solicitacao de", _status); 
    if(!animal->estaDisponivelParaAdocao())
        throw AnimalIndisponivelException(animal->getNome());
    
    _solicitante=usuario;
    _animal=animal;
    _dataSolicitacao=data;
    _status="Pendente";
    _animal->atualizarStatus(Animal::EM_PROCESSO_ADOCAO);

}

// funcionario aprova o pedido de adocao. Muda o status de adocao e atualiza o status do animal (adotado)
void Adocao::aprovar(Funcionario* funcionario, std::string data, std::string justificativa){
    if(funcionario==nullptr)
        throw std::invalid_argument("Funcionario nao pode ser nulo.");
    if(data.empty())
        throw std::invalid_argument("Data da avaliacao nao pode ser vazia.");
    if(_status!= "Pendente") // pendente so existe depois de registrarSolicitacao. So aprova adocoes pendentes.
        throw AdocaoOperacaoInvalidaException("aprovar", _status);
    if(_animal->getStatus()!=Animal::EM_PROCESSO_ADOCAO) // com a adocao Pendentente, o animal deve estar "Em processo de adocao" para a solicitacao ser aprovada
        throw AnimalIndisponivelException(_animal->getNome());
    
    _avaliador=funcionario;
    _dataAvaliacao=data;
    _justificativa=justificativa;
    _status="Aprovada";

    _animal->atualizarStatus(Animal::ADOTADO);

}


// funcionario recusa o pedido de adocao. Muda status DA ADOCAO para "Recusada" e altera o status DO ANIMAL para disponivel
void Adocao::recusar(Funcionario* funcionario, std::string data, std::string justificativa){
    if(funcionario==nullptr)
        throw std::invalid_argument("Funcionario nao pode ser nulo.");
    if(data.empty())
        throw std::invalid_argument("Data da avaliacao nao pode ser vazia.");
    if(_status!= "Pendente")
        throw AdocaoOperacaoInvalidaException("recusar", _status);
    if(_animal->getStatus()!=Animal::EM_PROCESSO_ADOCAO)
        throw AnimalIndisponivelException(_animal->getNome());

    _avaliador=funcionario;
    _dataAvaliacao=data;
    _justificativa=justificativa;
    _status="Recusada";

    _animal->atualizarStatus(Animal::DISPONIVEL);

}

void Adocao::cancelarSolicitacao(){
    if(_status != "Pendente"){ 
        throw AdocaoOperacaoInvalidaException("cancelar", _status);
    }
    if(_animal->getStatus()!=Animal::EM_PROCESSO_ADOCAO)
        throw AnimalIndisponivelException(_animal->getNome());

    _status="Cancelada";
    _animal->atualizarStatus(Animal::DISPONIVEL);
}

// GETTERS

int Adocao::getCodigo() const{
    return _codigo;
}

std::string Adocao::getDataSolicitacao() const{
    return _dataSolicitacao;
}
std::string Adocao::getDataAvaliacao() const{
    return _dataAvaliacao;
}
std::string Adocao::getStatus() const {
    return _status;
}
std::string Adocao::getJustificativa() const{
    return _justificativa;
}
Usuario* Adocao::getSolicitante() const{
    return _solicitante;
}
Funcionario* Adocao::getAvaliador() const{
    return _avaliador;
}
Animal* Adocao::getAnimal() const{
    return _animal;
}