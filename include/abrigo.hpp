#ifndef ABRIGO_HPP
#define ABRIGO_HPP
#include <memory>
#include <string>
#include <vector>
#include "animal.hpp"
#include "cao.hpp"
#include "gato.hpp"
#include "visita.hpp"

class Abrigo{
private:
    std::vector<std::unique_ptr<Animal>> animais;   //animais cadastrados
    std::vector<Visita> visitas;                    //visitas agendadas

    int buscarPosicaoAnimal(int codigo) const;
    int buscarPosicaoVisita(int codigo) const;

public:
    Abrigo() = default;
   // Gestão de Animais
    void cadastrarGato(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& caracteristica, const std::string& status);

    void cadastrarCao(int codigo, const std::string& nome, const std::string& raca, int idade, const std::string& porte, const std::string& caracteristica, const std::string& status, bool adestrado);

    void atualizarStatusAnimal(int codigo, const std::string& novoStatus);
    bool estaDisponivelParaAdocao(int codigo) const;
    void atualizarAdestramentoCao(int codigo, bool adestrado);
    std::string getStatusAnimal(int codigo) const;

    // Gestão de Visitas
    std::string agendarVisita(int codigo, const std::string& nome,const std::string& data, const std::string& horario, int codigoAnimal);
    void confirmarVisita(int codigo);
    void cancelarVisita(int codigo);
    void realizarVisita(int codigo);
    void remarcarVisita(int codigo, const std::string& novaData, const std::string& novoHorario);

    // Leitura para UI ou listagens
    //const std::vector<std::unique_ptr<Animal>>& getAnimais() const;
    //const std::vector<Visita>& getVisitas() const;
};

#endif