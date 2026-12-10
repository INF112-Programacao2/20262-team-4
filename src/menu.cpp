#include "menu.hpp"
#include "excecoes.hpp"
#include "registroMedico.hpp"
#include "relatorio.hpp"
#include "relatorioAnimais.hpp"
#include "relatorioVisitas.hpp"
#include "relatorioDoacoes.hpp"
#include "relatorioRegistrosMedicos.hpp"
#include "relatorioFuncionarios.hpp"
#include "relatorioUsuarios.hpp"
#include "doacao.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <memory>
#include <fstream>

//funcoes auxiliares de leitura
//loop ate o usuario inserir um argumento valido
static int lerInt(const std::string& pergunta) {
    int v;
    std::cout << pergunta;
    while (!(std::cin >> v)) {
        if (std::cin.eof()) std::exit(0);
        //limpa o erro e descarta a linha digitada errada
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Numero invalido, tente de novo: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return v;
}

static double lerDouble(const std::string& pergunta) {
    double v;
    std::cout << pergunta;
    while (!(std::cin >> v)) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Valor invalido, tente de novo: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return v;
}

//le a linha inteira
static std::string lerTexto(const std::string& pergunta) {
    std::string s;
    std::cout << pergunta;
    std::getline(std::cin, s);
    return s;
}
// leitura de dados ja fixos 
static std::string lerPorte() {
    while (true) {
        int opcao = lerInt("Porte (1 = Pequeno, 2 = Medio, 3 = Grande): ");

        switch (opcao) {
            case 1: return "Pequeno";
            case 2: return "Medio";
            case 3: return "Grande";
            default:
                std::cout << "Opcao invalida. Escolha 1, 2 ou 3." << std::endl;
        }
    }
}

static std::string lerGenero() {
    while (true) {
        int opcao = lerInt("Genero (1 = Macho, 2 = Femea): ");

        switch (opcao) {
            case 1: return "Macho";
            case 2: return "Femea";
            default:
                std::cout << "Opcao invalida. Escolha 1 ou 2." << std::endl;
        }
    }
}

static std::string lerStatus() {
    while (true) {
        int opcao = lerInt(
            "Status (1 = Disponivel, 2 = Em tratamento, "
            "3 = Em processo de adocao, 4 = Adotado): "
        );

        switch (opcao) {
            case 1: return "Disponivel";
            case 2: return "Em tratamento";
            case 3: return "Em processo de adocao";
            case 4: return "Adotado";
            default:
                std::cout << "Opcao invalida. Escolha de 1 a 4." << std::endl;
        }
    }
}

static double lerValorDoacao(){
    while(true){
        double valor = lerDouble("Valor (R$): ");

        try{
            Doacao::ValidarValor(valor);
            return valor;
        }catch(const DadoInvalidoException& e){
            std::cout << e.what() << std::endl;
        }
    }
}

static std::string lerItemDoacao(){
    while(true){
        std::string item = lerTexto("Item: ");

        try{
            Doacao::ValidarItem(item);
            return item;
        }catch(const DadoInvalidoException& e){
            std::cout << e.what() << std::endl;
        }
    }
}

static int lerQuantidadeDoacao(){
    while(true){
        int quantidade = lerInt("Quantidade: ");

        try{
            Doacao::ValidarQuantidade(quantidade);
            return quantidade;
        }catch(const DadoInvalidoException& e){
            std::cout << e.what() << std::endl;
        }
    }
}

static std::string lerDataDoacao(){
    while(true){
        std::string data = lerTexto("Data (dd/mm/aaaa): ");

        try{
            Doacao::ValidarData(data);
            return data;
        }catch(const DadoInvalidoException& e){
            std::cout << e.what() << std::endl;
        }
    }
}

// Le a descricao ate o usuario inserir uma valida
static std::string lerDescricaoRegistroMedico(){
    while(true){
        std::string descricao = lerTexto("Descricao: ");

        try{
            RegistroMedico::ValidarDescricao(descricao);
            return descricao;
        }catch(const DadoInvalidoException& e){
            std::cout << e.what() << std::endl;
        }
    }
}

// Le a data ate o usuario inserir uma valida
static std::string lerDataRegistroMedico(){
    while(true){
        std::string data = lerTexto("Data (dd/mm/aaaa): ");

        try{
            RegistroMedico::ValidarData(data);
            return data;
        }catch(const DadoInvalidoException& e){
            std::cout << e.what() << std::endl;
        }
    }
}

//login do usuario
//entra se o codigo ja existe, senao faz o cadastro
static Usuario* entrarComoUsuario(std::vector<std::unique_ptr<Usuario>>& lista) {
    int codigo = lerInt("Seu codigo de usuario: ");
    //procura um usuario ja cadastrado com esse codigo
    for (auto& u : lista) {
        if (u->getCodigo() == codigo) {
            std::cout << "Bem-vindo(a) de volta, " << u->getNome() << "!" << std::endl;
            return u.get();
        }
    }
    //cadastra um novo usuario
    std::cout << "Codigo novo, vamos fazer o cadastro." << std::endl;
    std::string nome = lerTexto("Nome: ");
    std::string endereco = lerTexto("Endereco: ");
    std::string telefone = lerTexto("Telefone: ");
    lista.push_back(std::make_unique<Usuario>(codigo, nome, endereco, telefone));
    std::cout << "Cadastro realizado!" << std::endl;
    return lista.back().get();
}

//mesma logica para funcionarios
static Funcionario* entrarComoFuncionario(std::vector<std::unique_ptr<Funcionario>>& lista) {
    int codigo = lerInt("Seu codigo de funcionario: ");
    for (auto& f : lista) {
        if (f->getCodigo() == codigo) {
            std::cout << "Bem-vindo(a) de volta, " << f->getNome() << "!" << std::endl;
            return f.get();
        }
    }
    std::cout << "Codigo novo, vamos fazer o cadastro." << std::endl;
    std::string nome = lerTexto("Nome: ");
    std::string endereco = lerTexto("Endereco: ");
    std::string telefone = lerTexto("Telefone: ");
    lista.push_back(std::make_unique<Funcionario>(codigo, nome, endereco, telefone));
    std::cout << "Cadastro realizado!" << std::endl;
    return lista.back().get();
}

//menu inicial do programa
void Menu::executar() {
    while (true) {
        std::cout << "\n===== ABRIGO DE ANIMAIS =====\n";
        std::cout << "1 - Entrar como Usuario\n";
        std::cout << "2 - Entrar como Funcionario\n";
        std::cout << "0 - Sair\n";
        int op = lerInt("Opcao: ");

        //erros aparecem como mensagem e o menu volta
        try {
            if (op == 0) {
                std::cout << "Ate logo!" << std::endl;
                return;
            } else if (op == 1) {
                rodarSessao(*entrarComoUsuario(usuarios));
            } else if (op == 2) {
                rodarSessao(*entrarComoFuncionario(funcionarios));
            } else {
                std::cout << "Opcao invalida." << std::endl;
            }
        } catch (const AbrigoException& e) {
            std::cout << "Erro: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Erro inesperado: " << e.what() << std::endl;
        }
    }
}

//sessao de uma pessoa logada
void Menu::rodarSessao(Pessoa& pessoa) {
    while (true) {
        pessoa.exibirMenu();    //polimorfismo: cada tipo de pessoa mostra o seu menu
        int op = lerInt("Opcao: ");
        if (op == 0) return;

        try {
            //polimorfismo: cada tipo de pessoa executa o seu conjunto de opcoes
            pessoa.executarOpcao(op, *this);
        } catch (const StatusInvalidoException& e) {
            std::cout << "Status invalido. " << e.what() << std::endl;
        } catch (const PorteInvalidoException& e) {
            std::cout << "Porte invalido. " << e.what() << std::endl;
        } catch (const GeneroInvalidoException& e) {
            std::cout << "Genero invalido. " << e.what() << std::endl;
        } catch (const RegistroNaoEncontradoException& e) {
            std::cout << "Nao encontrado: " << e.what() << std::endl;
        } catch (const AbrigoException& e) {
            std::cout << "Erro: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Erro inesperado: " << e.what() << std::endl;
        }
    }
}

//mostra os dados de todos os animais cadastrados
void Menu::listarAnimais() const {
    const auto& animais = abrigo.getAnimais();
    if (animais.empty()) {
        std::cout << "Nenhum animal cadastrado." << std::endl;
        return;
    }
    for (const auto& a : animais) {
        a->fornecerDados();
    }
}

//submenu de relatorios do funcionario
void Menu::menuRelatorios() const {
    while (true) {
        std::cout << "\n=== RELATORIOS ===\n";
        std::cout << "1. Relatorio de Animais\n";
        std::cout << "2. Relatorio de Visitas\n";
        std::cout << "3. Relatorio de Doacoes\n";
        std::cout << "4. Relatorio de Registros Medicos\n";
        std::cout << "5. Relatorio de Usuarios\n";
        std::cout << "6. Relatorio de Funcionarios\n";
        std::cout << "0. Voltar\n";
        int op = lerInt("Opcao: ");
        if (op == 0) return;

        //cada opcao cria um tipo diferente de relatorio
        std::unique_ptr<Relatorio> relatorio;
        std::string nomePadrao;

        switch (op) {
            case 1:
                relatorio = std::make_unique<RelatorioAnimais>(abrigo);
                nomePadrao = "relatorio_animais.txt";
                break;
            case 2:
                relatorio = std::make_unique<RelatorioVisitas>(abrigo);
                nomePadrao = "relatorio_visitas.txt";
                break;
            case 3:
                relatorio = std::make_unique<RelatorioDoacoes>(abrigo);
                nomePadrao = "relatorio_doacoes.txt";
                break;
            case 4:
                relatorio = std::make_unique<RelatorioRegistrosMedicos>(abrigo);
                nomePadrao = "relatorio_registros_medicos.txt";
                break;
            case 5:
                relatorio = std::make_unique<RelatorioUsuarios>(usuarios);
                nomePadrao = "relatorio_usuarios.txt";
                break;
            case 6:
                relatorio = std::make_unique<RelatorioFuncionarios>(funcionarios);
                nomePadrao = "relatorio_funcionarios.txt";
                break;
            default:
                std::cout << "Opcao invalida." << std::endl;
                continue;   //volta para o submenu sem gerar nada
        }

        // salva sempre na pasta tests
        std::string nome = "tests/" + nomePadrao;

        try {
            relatorio->gerarArquivo(nome);

            // exibe na tela o conteudo do relatorio que acabou de ser salvo
            std::ifstream leitura(nome);
            std::string linha;
            std::cout << std::endl;
            while (std::getline(leitura, linha)) {
                std::cout << linha << std::endl;
            }
            leitura.close();

            std::cout << "Relatorio gerado em '" << nome << "'." << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Erro: " << e.what() << std::endl;
        }
    }
}

//opcoes do menu do usuario 
void Menu::opcoesUsuario(Usuario& u, int opcao) {
    switch (opcao) {
        case 1:
            u.buscarAnimal(abrigo, lerTexto("Buscar (digite nome, raca ou especie): "));
            break;
        case 2:
            u.adicionarFavorito(abrigo, lerInt("Codigo do animal: "));
            break;
        case 3:
            u.removerFavorito(lerInt("Codigo do animal: "));
            break;
        case 4:
            u.consultarFavoritos(abrigo);
            break;
        case 5: {
            int codAnimal = lerInt("Codigo do animal: ");
            abrigo.getAnimal(codAnimal);           //lanca RegistroNaoEncontradoException se nao existir
            if(!abrigo.getAnimal(codAnimal)->estaDisponivelParaAdocao())
                throw std::invalid_argument("Animal nao disponivel para visita.");
            std::string data = lerTexto("Data (dd/mm/aaaa): ");
            Visita::validarData(data);             //erro imediato, antes de pedir o horario

            std::string horario = lerTexto("Horario (hh:mm): ");
            std::string status = u.agendarVisita(abrigo, proximaVisita, data, horario, codAnimal);
            std::cout << "Visita " << proximaVisita << " agendada (" << status << ")." << std::endl;
            proximaVisita++;
            break;
        }
        case 6:
            u.cancelarVisita(abrigo, lerInt("Codigo da visita: "));
            std::cout << "Visita cancelada." << std::endl;
            break;
       case 7: {
            // Doacao pode ser em dinheiro ou em item
            int tipo = lerInt("Doacao em (1 = dinheiro, 2 = item): ");
            if(tipo == 1){
                double valor = lerValorDoacao();
                std::string data = lerDataDoacao();
                int cod = u.fazerDoacao(abrigo, valor, data);
                std::cout << "Obrigado! Codigo da doacao: " << cod << std::endl;
                if(lerInt("Deseja emitir o recibo? (1 = sim, 0 = nao): ") == 1)
                    abrigo.getDoacoes().back().EmitirRecibo(std::cout);

            }else if(tipo == 2){
                std::string item = lerItemDoacao();
                int quantidade = lerQuantidadeDoacao();
                std::string data = lerDataDoacao();
                int cod = u.fazerDoacaoMaterial(abrigo, item, quantidade, data);
                std::cout << "Obrigado! Codigo da doacao: " << cod << std::endl;
                if(lerInt("Deseja emitir o recibo? (1 = sim, 0 = nao): ") == 1)
                    abrigo.getDoacoes().back().EmitirRecibo(std::cout);

            }else{
                std::cout << "Tipo invalido." << std::endl;
            }

            break;
        }
        case 8: {
            int codAnimal = lerInt("Codigo do animal: ");
            std::string data = lerTexto("Data (dd/mm/aaaa): ");
            //o Abrigo cria e guarda a adocao
            //se a solicitacao falhar, nada e guardado
            u.solicitarAdocao(abrigo, proximaAdocao, codAnimal, data);
            //so incrementa se a solicitacao deu certo
            proximaAdocao++;
            break;
        }
        case 9:
            u.consultarSolicitacoes(abrigo);
            break;
        case 10:
            u.cancelarSolicitacao(abrigo.getAdocao(lerInt("Codigo da solicitacao: ")));
            break;
        case 11:
            listarAnimais();
            break;
        default:
            std::cout << "Opcao invalida." << std::endl;
    }
}

//opcoes do menu do funcionario 
void Menu::opcoesFuncionario(Funcionario& f, int opcao) {
    switch (opcao) {
        case 1: {
            //le os dados comuns e depois o que e especifico de cada especie
            int tipo = lerInt("Tipo (1 = gato, 2 = cao): ");
            if (tipo != 1 && tipo != 2) {
                std::cout << "Tipo invalido." << std::endl;
                break;
            }

            //tratamento dos dados inseridos pelo funcionario 
            while (true) {
                try {
                    int cod = lerInt("Codigo: ");
                    std::string nome = lerTexto("Nome: ");
                    std::string raca = lerTexto("Raca: ");
                    int idade = lerInt("Idade: ");
                    std::string porte = lerPorte();
                    std::string genero = lerGenero();
                    std::string caracteristica = lerTexto("Caracteristica: ");
                    std::string status = lerStatus();

                    if (tipo == 1) {
                        bool convive = lerInt("Convive com outros gatos? (1 = sim, 0 = nao): ") == 1;
                        f.cadastrarGato(abrigo, cod, nome, raca, idade, porte, genero, caracteristica, status, convive);
                        std::cout << "Gato cadastrado." << std::endl;
                    } else {
                        //so o cao tem o atributo adestrado
                        bool adestrado = lerInt("Adestrado? (1 = sim, 0 = nao): ") == 1;
                        f.cadastrarCao(abrigo, cod, nome, raca, idade, porte, genero, caracteristica, status, adestrado);
                        std::cout << "Cao cadastrado." << std::endl;
                    }
                    break;  
                } catch (const DadoInvalidoException& e) {
                    std::cout << "Erro: " << e.what() << std::endl;
                    if (lerInt("Tentar novamente? (1 = sim, 0 = nao): ") != 1)
                        break;
                }
                
            }
            break;
        }
        case 2: {
            int cod = lerInt("Codigo do animal: ");
            std::string status = lerStatus();
            f.mudarStatusAnimal(abrigo, cod, status);

            std::cout << "Status atualizado para "
                    << abrigo.getStatusAnimal(cod) << "." << std::endl;
            break;
        }
        case 3: {
            int cod = lerInt("Codigo do animal: ");
            // Verifica se o animal existe antes de solicitar os outros dados
            abrigo.getAnimal(cod);
            std::string data = lerDataRegistroMedico();
            std::string descricao = lerDescricaoRegistroMedico();
            f.registrarAtendimentoMedico(abrigo, cod, descricao, data);
            break;
        }
        case 4:
            f.consultarVisitasAgendadas(abrigo);
            break;
        case 5: {
            //primeiro lista as solicitacoes pendentes para o funcionario escolher uma
            bool temPendente = false;
            for (const Adocao& a : abrigo.getAdocoes()) {
                if (a.getStatus() == "Pendente") {
                    temPendente = true;
                    std::cout << "Solicitacao " << a.getCodigo()
                    << " | Solicitante: " << a.getSolicitante()->getNome()
                    << " | Animal: " << a.getAnimal()->getNome()
                    << " | Data: " << a.getDataSolicitacao() << std::endl;
                }
            }
            if (!temPendente) {
                std::cout << "Nenhuma solicitacao pendente." << std::endl;
                break;
            }
            //depois le a solicitacao escolhida e a decisao
            Adocao& adocao = abrigo.getAdocao(lerInt("Codigo da solicitacao: "));
            bool aprovado = lerInt("Aprovar? (1 = sim, 0 = nao): ") == 1;
            std::string data = lerTexto("Data (dd/mm/aaaa): ");
            std::string justificativa = lerTexto("Justificativa: ");
            f.avaliarAdocao(adocao, aprovado, data, justificativa);
            break;
        }
        case 6:
            listarAnimais();
            break;
        case 7:
            {
                int codigoAnimal = lerInt("Codigo do animal: ");
                bool encontrou = false;

                std::cout << "\n";
                std::cout << "========================================\n";
                std::cout << "       HISTORICO DE REGISTROS MEDICOS\n";
                std::cout << "========================================\n";
                std::cout << "Animal: " << codigoAnimal << "\n";
                for(const RegistroMedico& registro : abrigo.getRegistrosMedicos()){
                    if(registro.getCodigoAnimal() == codigoAnimal){
                        std::cout << "\n----------------------------------------\n";
                        std::cout << "CODIGO DO REGISTRO: " << registro.getCodigoRegistro() << std::endl;
                        std::cout << "CODIGO ANIMAL: " << registro.getCodigoAnimal() << std::endl;
                        std::cout << "DATA: " << registro.getData() << std::endl;
                        std::cout << "DESCRICAO: " << registro.getDescricaoTratamento() << std::endl;
                        encontrou = true;
                    }
                }
                if(!encontrou)
                    std::cout << "Nenhum registro medico encontrado para este animal." << std::endl;

                std::cout << "========================================\n";
            }
        break;
        case 8:
            abrigo.confirmarVisita(lerInt("Codigo da visita: "));
            std::cout << "Visita confirmada." << std::endl;
            break;
        case 9:
            abrigo.realizarVisita(lerInt("Codigo da visita: "));
            std::cout << "Visita realizada." << std::endl;
            break;
        case 10: {
            int cod = lerInt("Codigo da visita: ");
            std::string data = lerTexto("Nova data (dd/mm/aaaa): ");
            Visita::validarData(data);
            std::string horario = lerTexto("Novo horario (hh:mm): ");
            abrigo.remarcarVisita(cod, data, horario);
            std::cout << "Visita remarcada." << std::endl;
            break;
        }
        case 11:
            menuRelatorios();
            break;
        default:
            std::cout << "Opcao invalida." << std::endl;
    }
}