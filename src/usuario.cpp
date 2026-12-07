#include "usuario.hpp"
#include "excecoes.hpp"
#include "menu.hpp"

#include <algorithm>

Usuario::Usuario(int codigo, std::string nome, std::string endereco, std::string telefone)
    : Pessoa(codigo, nome, endereco, telefone) {}

void Usuario::exibirMenu() { //interface
    std::cout << "\n=== MENU DO USUARIO: " << nome << " ===\n";
    std::cout << "1. Buscar Animal\n2. Adicionar Favorito\n3. Remover Favorito\n";
    std::cout << "4. Consultar Favoritos\n5. Agendar Visita\n6. Cancelar Visita\n";
    std::cout << "7. Fazer Doacao\n8. Solicitar Adocao\n9. Consultar Solicitacoes\n";
    std::cout << "10. Cancelar Solicitacao\n11. Listar Animais\n0. Sair\n";
}

// executa a opcao escolhida usando o conjunto de opcoes do usuario
void Usuario::executarOpcao(int opcao, Menu& menu) {
    menu.opcoesUsuario(*this, opcao);
}

void Usuario::buscarAnimal(const Abrigo& abrigo, std::string termo) const {
    if (termo.empty()) {
        throw DadoInvalidoException("Termo de busca nao pode ser vazio.");
    }

    bool encontrou = false;
    std::cout << "\n--- Resultados da busca por '" << termo << "' ---\n";
    for (const auto& a : abrigo.getAnimais()) {
        if (a != nullptr && (a->getNome().find(termo) != std::string::npos ||
                             a->getEspecie().find(termo) != std::string::npos ||
                             a->getRaca().find(termo) != std::string::npos)) {
            a->fornecerDados();
            encontrou = true;
        }
    }
    if (!encontrou) {
        throw DadoInvalidoException("Nenhum animal encontrado com o termo: " + termo);
    }
}

void Usuario::adicionarFavorito(const Abrigo& abrigo, int codigoAnimal) {
    if (static_cast<int>(favoritos.size()) >= MAX_FAVORITOS) {
        throw LimiteFavoritosException(MAX_FAVORITOS);
    }
    if (std::find(favoritos.begin(), favoritos.end(), codigoAnimal) != favoritos.end()) {
        throw DadoInvalidoException("Este animal ja esta na sua lista de favoritos.");
    }

    abrigo.getAnimal(codigoAnimal); // Valida se o animal existe no abrigo

    favoritos.push_back(codigoAnimal);
    std::cout << "Animal #" << codigoAnimal << " adicionado aos favoritos!\n";
}

void Usuario::removerFavorito(int codigoAnimal) {
    auto it = std::find(favoritos.begin(), favoritos.end(), codigoAnimal);
    if (it == favoritos.end()) {
        throw RegistroNaoEncontradoException("Favorito", codigoAnimal);
    }
    favoritos.erase(it);
    std::cout << "Animal #" << codigoAnimal << " removido dos favoritos.\n";
}

void Usuario::consultarFavoritos(const Abrigo& abrigo) const {
    if (favoritos.empty()) {
        throw DadoInvalidoException("Sua lista de favoritos esta vazia.");
    }

    std::cout << "\n--- Favoritos de " << nome << " ---\n";
    for (int codFav : favoritos) {
        Animal* a = abrigo.getAnimal(codFav);
        a->fornecerDados();
    }
}

std::string Usuario::agendarVisita(Abrigo& abrigo, int codigoVisita, std::string data, std::string horario, int codigoAnimal) {
    return abrigo.agendarVisita(codigoVisita, this->nome, data, horario, codigoAnimal);
}

void Usuario::cancelarVisita(Abrigo& abrigo, int codigoVisita) {
    abrigo.cancelarVisita(codigoVisita);
}

int Usuario::fazerDoacao(double valor, std::string data) {
    if (valor <= 0.0 || data.empty()) {
        throw DadoInvalidoException("Valor ou data invalidos para doacao.");
    }
    Doacao d(valor, data);
    d.RegistrarContribuicao();
    return d.getCodigoDoacao();
}

int Usuario::fazerDoacaoMaterial(std::string item, int quantidade, std::string data) {
    if (quantidade <= 0 || data.empty() || item.empty()) {
        throw DadoInvalidoException("Quantidade, data ou item invalidos para doacao.");
    }
    Doacao d(item, quantidade, data);
    d.RegistrarContribuicao();
    return d.getCodigoDoacao();
}

// a adocao e criada e guardada pelo proprio Abrigo
void Usuario::solicitarAdocao(Abrigo& abrigo, int codigoAdocao, int codigoAnimal, std::string data) {
    abrigo.solicitarAdocao(codigoAdocao, this, codigoAnimal, data);
    std::cout << "Solicitacao de adocao #" << codigoAdocao << " registrada!\n";
}

void Usuario::consultarSolicitacoes(const Abrigo& abrigo) const {
    bool encontrou = false;
    std::cout << "\n--- Solicitacoes de Adocao de " << nome << " ---\n";
    for (const Adocao& ad : abrigo.getAdocoes()) {
        if (ad.getSolicitante() != nullptr && ad.getSolicitante()->getCodigo() == this->codigo) {
            std::cout << "Adocao #" << ad.getCodigo()
                      << " | Animal: " << ad.getAnimal()->getNome()
                      << " | Data: " << ad.getDataSolicitacao()
                      << " | Status: " << ad.getStatus() << "\n";
            encontrou = true;
        }
    }
    if (!encontrou) {
        throw DadoInvalidoException("Nenhuma solicitacao encontrada para este usuario.");
    }
}

void Usuario::cancelarSolicitacao(Adocao& adocao) {
    if (adocao.getSolicitante() == nullptr || adocao.getSolicitante()->getCodigo() != this->codigo) {
        throw DadoInvalidoException("Esta solicitacao nao pertence ao usuario atual.");
    }
    adocao.cancelarSolicitacao();
    std::cout << "Solicitacao #" << adocao.getCodigo() << " cancelada.\n";
}