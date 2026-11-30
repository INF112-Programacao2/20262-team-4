#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#include <string>

// superclasse Animal: define os atributos e metodos comuns a todos os animais do abrigo
class Animal {
    private:
        int codigo;
        std::string nome;
        std::string especie;
        std::string raca;
        int idade;
        std::string porte;
        std::string caracteristicaPrincipal;
        std::string status;

    public:
        // valores validos de status
        static const std::string DISPONIVEL;
        static const std::string EM_TRATAMENTO;
        static const std::string EM_PROCESSO_ADOCAO;
        static const std::string ADOTADO;

        // valores validos de porte
        static const std::string PEQUENO;
        static const std::string MEDIO;
        static const std::string GRANDE;

        // construtor e destrutor
        Animal(int codigo, std::string nome, std::string especie, std::string raca,
               int idade, std::string porte, std::string caracteristicaPrincipal,
               std::string status);
        // destrutor virtual garante a destruicao correta de objetos filhos
        virtual ~Animal();

        // getters
        int getCodigo() const;
        std::string getNome() const;
        std::string getEspecie() const;
        std::string getRaca() const;
        int getIdade() const;
        std::string getPorte() const;
        std::string getCaracteristicaPrincipal() const;
        std::string getStatus() const;

        // setters
        void setCodigo(int codigo);
        void setNome(std::string nome);
        void setEspecie(std::string especie);
        void setRaca(std::string raca);
        void setIdade(int idade);
        void setPorte(std::string porte);
        void setCaracteristicaPrincipal(std::string caracteristica);
        void setStatus(std::string status);

        // funcoes
        // verifica se o status é valido
        static bool statusValido(const std::string &status);
        // imprime os dados comuns
        virtual void fornecerDados() const;
        // altera o status do animal
        void atualizarStatus(std::string novoStatus);
        // retorna true somente se o status for disponivel
        bool estaDisponivelParaAdocao() const;
};

#endif
