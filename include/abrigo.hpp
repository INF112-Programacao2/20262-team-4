#ifndef ABRIGO_HPP
#define ABRIGO_HPP
#include <memory>
#include <string>
#include <vector>
#include "animal.hpp"
#include "cao.hpp"
#include "gato.hpp"
#include "visita.hpp"
#include "adocao.hpp"
#include "doacao.hpp"
#include "registroMedico.hpp"

//guarda e gerencia os dados do sistema (de animais, visitas e adocoes)
class Abrigo{
private:
    std::vector<std::unique_ptr<Animal>> animais;   //animais cadastrados
    std::vector<Visita> visitas;                    //visitas agendadas
    std::vector<Adocao> adocoes;                    //solicitacoes de adocao (unica fonte de verdade)
    std::vector<Doacao> doacoes;                    //doacoes feitas
    std::vector<RegistroMedico> registrosMedicos;   //registros medicos cadastrados

    //funcoes que retornam a posicao no vetor ou lancam excecao
    //servem de apoio para os metodos publicos
    int buscarPosicaoAnimal(int codigo) const;
    int buscarPosicaoVisita(int codigo) const;
    int buscarPosicaoAdocao(int codigo) const;

public:
    Abrigo() = default;

    // Gestão de Animais
    void cadastrarGato(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& genero, const std::string& caracteristica, const std::string& status, bool conviveComOutrosGatos = false);

    void cadastrarCao(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& genero, const std::string& caracteristica, const std::string& status, bool adestrado);

    void atualizarStatusAnimal(int codigo, const std::string& novoStatus);
    bool estaDisponivelParaAdocao(int codigo) const;
    void atualizarAdestramentoCao(int codigo, bool adestrado);
    std::string getStatusAnimal(int codigo) const;
    Animal* getAnimal(int codigo) const;

    // Gestão de Visitas
    //visita associada a um animal:
    std::string agendarVisita(int codigo, const std::string& nome,const std::string& data, const std::string& horario, int codigoAnimal);

    //localizar visita pelo codigo e atualizar status
    void confirmarVisita(int codigo);
    void cancelarVisita(int codigo);
    void realizarVisita(int codigo);
    void remarcarVisita(int codigo, const std::string& novaData, const std::string& novoHorario);

    //Gestao de adocoes
    //cria e registra a solicitacao (so guarda se a solicitacao for valida)
    void solicitarAdocao(int codigo, Usuario* usuario, int codigoAnimal, const std::string& data);
    //devolve a adocao guardada (lanca excecao se nao existir)
    Adocao& getAdocao(int codigo);

    // Gestao de doacoes 
    void registrarDoacao(const Doacao& doacao);

    // Gestao de registros medicos
    void registrarRegistroMedico(const RegistroMedico& registro);

    //getter para listagens
    const std::vector<std::unique_ptr<Animal>>& getAnimais() const;
    const std::vector<Visita>& getVisitas() const;
    const std::vector<Adocao>& getAdocoes() const;
    const std::vector<Doacao>& getDoacoes() const;
    const std::vector<RegistroMedico>& getRegistrosMedicos() const;
};

#endif