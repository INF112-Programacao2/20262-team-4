#include "funcionario.hpp"
#include "excecoes.hpp"
#include "menu.hpp"

Funcionario::Funcionario(int codigo, std::string nome, std::string endereco, std::string telefone)
    : Pessoa(codigo, nome, endereco, telefone) {}

void Funcionario::exibirMenu() {
    std::cout << "\n=== MENU DO FUNCIONARIO: " << nome << " ===\n";
    std::cout << "1. Cadastrar Animal\n2. Mudar Status Animal\n";
    std::cout << "3. Registrar Atendimento Medico\n4. Consultar Visitas Agendadas\n";
    std::cout << "5. Avaliar Adocao\n6. Listar Animais\n7. Ver Registros Medicos\n";
    std::cout << "8. Confirmar Visita\n9. Realizar Visita\n10. Remarcar Visita\n";
    std::cout << "11. Relatorios\n0. Sair\n";
}

// executa a opcao escolhida usando o conjunto de opcoes do funcionario
void Funcionario::executarOpcao(int opcao, Menu& menu) {
    menu.opcoesFuncionario(*this, opcao);
}

void Funcionario::cadastrarGato(Abrigo& abrigo, int codigo, std::string nome, std::string raca,
                                int idade, std::string porte, std::string genero, std::string caracteristica, std::string status,
                                bool conviveComOutrosGatos) {
    abrigo.cadastrarGato(codigo, nome, raca, idade, porte, genero, caracteristica, status, conviveComOutrosGatos);
}
void Funcionario::cadastrarCao(Abrigo& abrigo, int codigo, std::string nome, std::string raca,
                               int idade, std::string porte, std::string genero, std::string caracteristica, std::string status, bool adestrado) {
    abrigo.cadastrarCao(codigo, nome, raca, idade, porte, genero, caracteristica, status, adestrado);
}

void Funcionario::mudarStatusAnimal(Abrigo& abrigo, int codigoAnimal, std::string novoStatus) {
    abrigo.atualizarStatusAnimal(codigoAnimal, novoStatus);
}

void Funcionario::gerarRelatorioDoacoes(const Abrigo& abrigo) const {
    const std::vector<Doacao>& doacoes = abrigo.getDoacoes();
    double total = 0;
    if(doacoes.empty()){
        std::cout << "Nenhuma doacao registrada." << std::endl;
        return;
    }
    for(const Doacao& doacao : doacoes){
        std::cout << "Doacao #" << doacao.getCodigoDoacao() << " - " << doacao.getData();
        if(doacao.isMonetaria()){
            std::cout << " - R$ " << doacao.getValor();
            total += doacao.getValor();
        }else{
            std::cout << " - " << doacao.getQuantidade() << " x " << doacao.getItem();
        }
        std::cout << std::endl;
    }
    std::cout << "Total arrecadado em dinheiro: R$ " << total << std::endl;
}


void Funcionario::registrarAtendimentoMedico(Abrigo& abrigo, int codigoAnimal, std::string descricao, std::string data) {
    abrigo.getAnimal(codigoAnimal); // Garante que o animal existe no abrigo

    RegistroMedico reg(codigoAnimal, descricao, data);
    abrigo.registrarRegistroMedico(reg);
    std::cout << "Registro medico cadastrado com sucesso!" << std::endl;
}


void Funcionario::consultarVisitasAgendadas(const Abrigo& abrigo) const {
    bool encontrou = false;
    std::cout << "\n=== VISITAS AGENDADAS / CONFIRMADAS ===\n";
    for (const Visita& v : abrigo.getVisitas()) {
        if (v.getStatus() == StatusVisita::AGENDADA || v.getStatus() == StatusVisita::CONFIRMADA) {
            std::cout << "Visita #" << v.getCodigo()
                      << " | Visitante: " << v.getNomeVisitante()
                      << " | Data: " << v.getDataVisita()
                      << " as " << v.getHorarioVisita()
                      << " | Status: " << v.getStatusTexto();
            if (v.getAnimal() != nullptr) {
                std::cout << " | Animal: " << v.getAnimal()->getNome();
            }
            std::cout << "\n";
            encontrou = true;
        }
    }
    if (!encontrou) {
        std::cout << "Nenhuma visita agendada ou confirmada no momento.\n";
    }
}

void Funcionario::avaliarAdocao(Adocao& adocao, bool aprovado, std::string data, std::string justificativa) {
    if (aprovado) {
        adocao.aprovar(this, data, justificativa);
        std::cout << "Adocao #" << adocao.getCodigo() << " APROVADA por " << nome << "!\n";
    } else {
        if (justificativa.empty()) {
            throw DadoInvalidoException("Justificativa obrigatoria ao recusar uma adocao.");
        }
        adocao.recusar(this, data, justificativa);
        std::cout << "Adocao #" << adocao.getCodigo() << " RECUSADA por " << nome << ".\n";
    }
}
