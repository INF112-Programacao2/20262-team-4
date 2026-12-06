#include "animal.hpp"
#include "excecoes.hpp"
#include <cctype>
#include <iostream>

// definição das constantes de status
const std::string Animal::DISPONIVEL = "Disponivel";
const std::string Animal::EM_TRATAMENTO = "Em tratamento";
const std::string Animal::EM_PROCESSO_ADOCAO = "Em processo de adocao";
const std::string Animal::ADOTADO = "Adotado";

// definicao das constantes de porte
const std::string Animal::PEQUENO = "Pequeno";
const std::string Animal::MEDIO = "Medio";
const std::string Animal::GRANDE = "Grande";

// definicao das constantes de genero
const std::string Animal::MACHO = "Macho";
const std::string Animal::FEMEA = "Femea";

// converte para minusculas, para comparar texto sem diferenciar maiusculas
static std::string minusculas(std::string s) {
    for (char &c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

// construtor utiliza os setters para que os atributos sejam validados
Animal::Animal(int codigo, std::string nome, std::string especie, std::string raca,
               int idade, std::string porte, std::string genero, std::string caracteristicaPrincipal,
               std::string status) {
    setCodigo(codigo);
    setNome(nome);
    setEspecie(especie);
    setRaca(raca);
    setIdade(idade);
    setPorte(porte);
    setGenero(genero);
    setCaracteristicaPrincipal(caracteristicaPrincipal);
    setStatus(status);
}

Animal::~Animal() {}

// getters
int Animal::getCodigo() const { 
    return codigo; 
}
std::string Animal::getNome() const { 
    return nome; 
}
std::string Animal::getEspecie() const { 
    return especie; 
}
std::string Animal::getRaca() const { 
    return raca; 
}
int Animal::getIdade() const { 
    return idade; 
}
std::string Animal::getPorte() const { 
    return porte; 
}
std::string Animal::getGenero() const {
    return genero;
}
std::string Animal::getCaracteristicaPrincipal() const { 
    return caracteristicaPrincipal; 
}
std::string Animal::getStatus() const { 
    return status; 
}

// setters (validam antes de atribuir)
void Animal::setCodigo(int codigo) {
    if (codigo < 0) {
        throw DadoInvalidoException("Codigo do animal nao pode ser negativo");
    }
    this->codigo = codigo;
}

void Animal::setNome(std::string nome) {
    if (nome.empty()) {
        throw DadoInvalidoException("Nome nao pode ser vazio");
    }
    this->nome = nome;
}

void Animal::setEspecie(std::string especie) {
    if (especie.empty()) {
        throw DadoInvalidoException("Especie nao pode ser vazia");
    }
    this->especie = especie;
}

void Animal::setRaca(std::string raca) {
    if (raca.empty()) {
        throw DadoInvalidoException("Raca nao pode ser vazia");
    }
    this->raca = raca;
}

void Animal::setIdade(int idade) {
    if (idade < 0) {
        throw DadoInvalidoException("Idade nao pode ser negativa");
    }
    this->idade = idade;
}

// aceita qualquer combinacao de maiusculas/minusculas e guarda o valor padronizado
void Animal::setPorte(std::string porte) {
    std::string p = minusculas(porte);
    if (p == minusculas(PEQUENO)) {
        this->porte = PEQUENO;
    } else if (p == minusculas(MEDIO)) {
        this->porte = MEDIO;
    } else if (p == minusculas(GRANDE)) {
        this->porte = GRANDE;
    } else {
        throw PorteInvalidoException(porte);
    }
}

// aceita qualquer combinacao de maiusculas/minusculas e guarda o valor padronizado
void Animal::setGenero(std::string genero) {
    std::string g = minusculas(genero);
    if (g == minusculas(MACHO)) {
        this->genero = MACHO;
    } else if (g == minusculas(FEMEA)) {
        this->genero = FEMEA;
    } else {
        throw GeneroInvalidoException(genero);
    }
}

void Animal::setCaracteristicaPrincipal(std::string caracteristica) {
    if (caracteristica.empty()) {
        throw DadoInvalidoException("Caracteristica principal nao pode ser vazia");
    }
    this->caracteristicaPrincipal = caracteristica;
}

// aceita qualquer combinacao de maiusculas/minusculas e guarda o valor padronizado
void Animal::setStatus(std::string status) {
    std::string s = minusculas(status);
    if (s == minusculas(DISPONIVEL)) {
        this->status = DISPONIVEL;
    } else if (s == minusculas(EM_TRATAMENTO)) {
        this->status = EM_TRATAMENTO;
    } else if (s == minusculas(EM_PROCESSO_ADOCAO)) {
        this->status = EM_PROCESSO_ADOCAO;
    } else if (s == minusculas(ADOTADO)) {
        this->status = ADOTADO;
    } else {
        throw StatusInvalidoException(status);
    }
}

// imprime os dados comuns
void Animal::fornecerDados() const {
    std::cout << "--- Dados do Animal ---\n"
              << "Codigo: " << codigo << "\n"
              << "Nome: " << nome << "\n"
              << "Especie: " << especie << "\n"
              << "Genero: " << genero << "\n"
              << "Raca: " << raca << "\n"
              << "Idade: " << idade << " ano(s)\n"
              << "Porte: " << porte << "\n"
              << "Caracteristica Principal: " << caracteristicaPrincipal << "\n"
              << "Status: " << status << "\n";
}

// atualiza o status
void Animal::atualizarStatus(std::string novoStatus) {
    setStatus(novoStatus);
}

// um animal so pode ser adotado se estiver com status DISPONIVEL
bool Animal::estaDisponivelParaAdocao() const {
    return status == DISPONIVEL;
}