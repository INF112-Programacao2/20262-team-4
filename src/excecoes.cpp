#include "excecoes.hpp"

// implementacao das excecoes, com suas respectivas mensagens de erro 
AbrigoException::AbrigoException(const std::string &mensagem)
    : mensagem(mensagem) {}

AbrigoException::~AbrigoException() noexcept {}

const char* AbrigoException::what() const noexcept {
    return mensagem.c_str();
}

DadoInvalidoException::DadoInvalidoException(const std::string &mensagem)
    : AbrigoException(mensagem) {}

StatusInvalidoException::StatusInvalidoException(const std::string &status)
    : AbrigoException("Status invalido: '" + status +
                      "'. Use: Disponivel, Em tratamento, Em processo de adocao ou Adotado") {}

PorteInvalidoException::PorteInvalidoException(const std::string &porte)
    : AbrigoException("Porte invalido: '" + porte +
                      "'. Use: Pequeno, Medio ou Grande") {}

GeneroInvalidoException::GeneroInvalidoException(const std::string &genero)
    : AbrigoException("Genero invalido: '" + genero +
                      "'. Use: Macho ou Femea") {}

AnimalIndisponivelException::AnimalIndisponivelException(const std::string &nome)
    : AbrigoException("O animal '" + nome + "' nao esta disponivel para adocao") {}

RegistroNaoEncontradoException::RegistroNaoEncontradoException(const std::string &tipo, int codigo)
    : AbrigoException(tipo + " com codigo " + std::to_string(codigo) + " nao encontrado") {}

LimiteFavoritosException::LimiteFavoritosException(int limite)
    : AbrigoException("Limite de " + std::to_string(limite) + " favoritos atingido") {}


// a operacao nao é permitida no status atual da adocao, mas ela existe (diferente de StatusInvalido, que é para status que nao existem no animal)
AdocaoOperacaoInvalidaException::AdocaoOperacaoInvalidaException(const std::string &operacao, const std::string &status)
    : AbrigoException("Nao e possivel " + operacao + " uma adocao com status '" + status + "'") {}

DataPassadaException::DataPassadaException(const std::string &data) 
    : DadoInvalidoException("Data "+ data + " invalida.") {}