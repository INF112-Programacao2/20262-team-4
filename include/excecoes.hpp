#ifndef EXCECOES_HPP
#define EXCECOES_HPP

#include <exception>
#include <string>

// classe base de todas as excecoes do sistema do abrigo
class AbrigoException : public std::exception {
    protected:
        std::string mensagem;

    public:
        explicit AbrigoException(const std::string &mensagem);
        virtual ~AbrigoException() noexcept;
        virtual const char* what() const noexcept override;
};

// dado de entrada invalido (nome vazio, idade negativa, codigo duplicado)
class DadoInvalidoException : public AbrigoException {
    public:
        explicit DadoInvalidoException(const std::string &mensagem);
};

// status que nao faz parte dos status permitidos para o animal
class StatusInvalidoException : public AbrigoException {
    public:
        explicit StatusInvalidoException(const std::string &status);
};

// porte que nao e pequeno, medio ou grande
class PorteInvalidoException : public AbrigoException {
    public:
        explicit PorteInvalidoException(const std::string &porte);
};

// genero que nao e macho ou femea
class GeneroInvalidoException : public AbrigoException {
    public:
        explicit GeneroInvalidoException(const std::string &genero);
};

// operacao pedida para um animal que nao esta disponivel
class AnimalIndisponivelException : public AbrigoException {
    public:
        explicit AnimalIndisponivelException(const std::string &nome);
};

// busca por um codigo que nao existe (animal, visita...)
class RegistroNaoEncontradoException : public AbrigoException {
    public:
        explicit RegistroNaoEncontradoException(const std::string &tipo, int codigo);
};

// usuario tentou favoritar mais animais do que o permitido 
class LimiteFavoritosException : public AbrigoException {
    public:
        explicit LimiteFavoritosException(int limite);
};

// operacao (registrar, aprovar, recusar, cancelar) nao permitida 
class AdocaoOperacaoInvalidaException : public AbrigoException {
    public:
        explicit AdocaoOperacaoInvalidaException(const std::string &operacao, const std::string &status);
};

//data de visita que ja passou
class DataPassadaException : public DadoInvalidoException{
    public:
        explicit DataPassadaException(const std::string& data);
};

#endif