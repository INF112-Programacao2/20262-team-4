#ifndef FUNCIONARIO_HPP
#define FUNCIONARIO_HPP

#include "pessoa.hpp"
#include "abrigo.hpp"
#include "adocao.hpp"
#include "registroMedico.hpp"
#include "doacao.hpp"

class Funcionario : public Pessoa {
public:
    //construtor
    Funcionario(int codigo, std::string nome, std::string endereco, std::string telefone);

    //menu
    void exibirMenu() override;
    void executarOpcao(int opcao, Menu& menu) override;

    //métodos
    void cadastrarGato(Abrigo& abrigo, int codigo, std::string nome, std::string raca, 
                      int idade, std::string porte, std::string genero, std::string caracteristica, std::string status, bool conviveComOutrosGatos = false);
    void cadastrarCao(Abrigo& abrigo, int codigo, std::string nome, std::string raca,
                      int idade, std::string porte, std::string genero, std::string caracteristica, std::string status, bool adestrado);
    void mudarStatusAnimal(Abrigo& abrigo, int codigoAnimal, std::string novoStatus);
    void gerarRelatorioDoacoes(const Abrigo& abrigo) const;
    void registrarAtendimentoMedico(Abrigo& abrigo, int codigoAnimal, std::string descricao, std::string data);
    void consultarVisitasAgendadas(const Abrigo& abrigo) const;
    void avaliarAdocao(Adocao& adocao, bool aprovado, std::string data, std::string justificativa);
};

#endif