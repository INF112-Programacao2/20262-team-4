#ifndef USUARIO_HPP
#define USUARIO_HPP

#include "pessoa.hpp"
#include "abrigo.hpp"
#include "adocao.hpp"
#include "doacao.hpp"

#include <vector>


class Usuario : public Pessoa {
private:
    std::vector<int> favoritos; // guarda até 5 códigos de animais 
    static const int MAX_FAVORITOS = 5; //quantidade max de favoritar

public:
    Usuario(int codigo, std::string nome, std::string endereco, std::string telefone);

    void exibirMenu() override;
    void executarOpcao(int opcao, Menu& menu) override;

    //métodos
    void buscarAnimal(const Abrigo& abrigo, std::string termo) const;
    void adicionarFavorito(const Abrigo& abrigo, int codigoAnimal);
    void removerFavorito(int codigoAnimal);
    void consultarFavoritos(const Abrigo& abrigo) const;
    std::string agendarVisita(Abrigo& abrigo, int codigoVisita, std::string data, std::string horario, int codigoAnimal);
    void cancelarVisita(Abrigo& abrigo, int codigoVisita);
    int fazerDoacao(Abrigo& abrigo, double valor, std::string data);
    int fazerDoacaoMaterial(Abrigo& abrigo, std::string item, int quantidade, std::string data);void solicitarAdocao(Abrigo& abrigo, int codigoAdocao, int codigoAnimal, std::string data);
    void consultarSolicitacoes(const Abrigo& abrigo) const;
    void cancelarSolicitacao(Adocao& adocao);
};

#endif