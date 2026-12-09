#include <stdexcept>
#include <string>
#include <vector>
#include <iomanip>
#include <memory>
#include "usuario.hpp"
#include "funcionario.hpp"
#include "headless.hpp"
#include "abrigo.hpp"
#include "registroMedico.hpp"
#include "doacao.hpp"
#include "relatorioAnimais.hpp"
#include "relatorioVisitas.hpp"
#include "adocao.hpp"
#include "excecoes.hpp"
#include "relatorioDoacoes.hpp"
#include "relatorioRegistrosMedicos.hpp"
#include "relatorioFuncionarios.hpp"
#include "relatorioUsuarios.hpp"

//se a leitura da entrada falhou, limpa o erro e descarta o resto da linha
static void recuperarEntrada(std::ifstream& entrada){
    if(entrada.fail()){
        entrada.clear();                //limpa o estado de erro
        std::string lixo;
        std::getline(entrada, lixo);    //descarta o resto da linha
    }
}

//loop principal do modo headlees
//le um comando por vez
void Headless::executar(std::ifstream& entrada, std::ofstream& saida){
    std::string comando;
    Abrigo abrigo;              //dados de animais, visitas e adocoes
    std::vector<std::unique_ptr<Usuario>> usuarios;
    std::vector<std::unique_ptr<Funcionario>> funcionarios;

    saida << "=== MODO HEADLESS ===" << std::endl;
    //le a primeira palavra de cada linha (comando)
    while(entrada >> comando){
        try{
            if(comando == "STATUS"){
                saida << "OK: Sistema ativo." << std::endl;
            } 
            
            //PARTE DE CADASTRO DE ANIMAIS:
            else if (comando == "CAD_GATO"){
                std::string nome, raca, caracteristica, status, porte, genero;
                int idade, codigo, conviveInt;
                //convive com outros gatos (0 ou 1)
                if(!(entrada >> codigo >> idade >> porte >> genero >> std::quoted(status) >> conviveInt >> raca >> caracteristica)){
                    throw std::invalid_argument("Dados invalidos para CAD_GATO");
                }
                entrada.ignore(1, ' ');         //descarta o espaco antes do nome
                std::getline(entrada, nome);   //nome e o resto da linha

                bool convive(conviveInt);       //converte (int) para (bool)
                abrigo.cadastrarGato(codigo, nome, raca, idade, porte, genero, caracteristica, status, convive);
                saida << "OK: Gato codigo " << codigo << " (" << nome << ") cadastrado. " << std::endl;
            } 
            else if (comando == "CAD_CAO"){
                std::string nome, raca, caracteristica, status, porte, genero;
                int idade, codigo, adestradoInt;
                //adestrado vem como 0 ou 1 no arquivo
                if(!(entrada >> codigo >> idade >> porte >> genero >> std::quoted(status) >> adestradoInt >> raca >> caracteristica)){
                    throw std::invalid_argument("Dados invalidos para CAD_CAO");
                }
                entrada.ignore(1, ' ');
                std::getline(entrada, nome);
                
                bool adestrado(adestradoInt);   //converte (int) para (bool)
                abrigo.cadastrarCao(codigo, nome, raca, idade, porte, genero, caracteristica, status, adestrado);
                saida << "OK: Cao codigo " << codigo << " (" << nome << ") cadastrado. " << std::endl;
            } 
            else if(comando == "ANIMAL_STATUS"){
                int codigo;
                std::string novoStatus;
                if(!(entrada >> codigo >> std::quoted(novoStatus))){
                    throw std::invalid_argument("Dados invalidos para ANIMAL_STATUS.");
                }
                abrigo.atualizarStatusAnimal(codigo, novoStatus);
                //mostra o status ja gravado no animal
                saida << "OK: Status do animal " << codigo << " atualizado para " << abrigo.getStatusAnimal(codigo) << std::endl;
            }
            else if(comando == "ANIMAL_DISPONIVEL"){
                int codigo;
                if(!(entrada >> codigo)){
                    throw std::invalid_argument("Codigo invalido para ANIMAL_DISPONIVEL.");
                }
                if(abrigo.estaDisponivelParaAdocao(codigo)){
                    saida << "OK: Animal " << codigo << " disponivel para adocao." << std::endl;
                }
                else{
                    saida << "Animal " << codigo << " nao esta disponivel para adocao." << std::endl;
                }
            }
            else if(comando == "ANIMAL_ADESTRADO"){
                int codigo, adestradoInt;
                if(!(entrada >> codigo >> adestradoInt)){
                    throw std::invalid_argument("Dados invalidos para ANIMAL_ADESTRADO.");
                }
                bool adestrado(adestradoInt);
                abrigo.atualizarAdestramentoCao(codigo, adestrado);     //erro se o animal for gato
                if(adestrado){
                    saida << "OK: Adestramento do cao " << codigo << " atualizado para 'adestrado'." << std::endl;
                }
                else{
                    saida << "OK: Adestramento do cao " << codigo << " atualizado para 'nao adestrado'." << std::endl;
                }
            }
            
            //PARTE DE FUNCIONARIOS/USUARIOS:
            else if(comando == "CAD_USUARIO" || comando == "CAD_FUNC"){
                int codigo;
                std::string telefone, endereco, nome;
                if(!(entrada >> codigo >> telefone >> endereco)){
                    throw std::invalid_argument("Dados invalidos para " + comando + ".");
                }
                entrada.ignore(1, ' ');
                std::getline(entrada, nome);
                //depois da leitura, decide qual tipo de objeto criar
                if(comando == "CAD_USUARIO"){
                    usuarios.push_back(std::unique_ptr<Usuario>(new Usuario(codigo, nome, endereco, telefone)));
                    saida << "OK: Usuario " << codigo << " (" << nome << ") cadastrado." << std::endl;
                } 
                else {
                    funcionarios.push_back(std::unique_ptr<Funcionario>(new Funcionario(codigo, nome, endereco, telefone)));
                    saida << "OK: Funcionario " << codigo << " (" << nome << ") cadastrado." << std::endl;
                }
            }
            
            //PARTE DE REGISTRO MEDICO:
            else if(comando == "REG_MED"){
                int codAnimal;
                std::string data, descricao;
                if(!(entrada >> codAnimal >> data)){
                    throw std::invalid_argument("Dados invalidos para REG_MED.");
                }
                entrada.ignore(1,' ');
                std::getline(entrada, descricao);       //descricao = resto da linha
                    if(descricao.empty()){
                        throw std::invalid_argument("Descricao vazia para REG_MED.");
                    }
                    abrigo.getAnimal(codAnimal); // verifica se o animal existe
                    RegistroMedico reg(codAnimal, descricao, data);
                    abrigo.registrarRegistroMedico(reg);
                    saida << "OK: Registro medico " << reg.getCodigoRegistro() << " cadastrado para animal " << codAnimal << std::endl;
            }
            else if(comando == "VER_MED"){
                int codAnimal;
                if(!(entrada >> codAnimal)){
                    throw std::invalid_argument("Codigo de animal invalido.");
                }
                bool encontrou = false;
                for(const RegistroMedico& registro : abrigo.getRegistrosMedicos()){
                    if(registro.getCodigoAnimal() == codAnimal){
                        encontrou = true;
                        saida << "\nCODIGO: " << registro.getCodigoRegistro() << std::endl;
                        saida << "CODIGO ANIMAL: " << registro.getCodigoAnimal() << std::endl;
                        saida << "DATA: " << registro.getData() << std::endl;
                        saida << "DESCRICAO: " << registro.getDescricaoTratamento() << std::endl;
                    }
                }
                if(!encontrou)
                    saida << "Nenhum registro medico encontrado para este animal." << std::endl;
                saida << "OK: Consulta de registro medico concluida para " << codAnimal << std::endl;
            }
            
            //PARTE DE DOACAO
            else if(comando == "DOACAO_MONETARIA"){
                double valor;
                std::string data;
                if(!(entrada >> valor >> data)){
                    throw std::invalid_argument("Dados invalidos para DOACAO_MONETARIA.");
                }
                if(valor <= 0 || data.empty()){
                    throw std::invalid_argument("Valor ou data invalidos.");
                }
                Doacao d(valor, data);
                abrigo.registrarDoacao(d);
                saida << "OK: Doacao monetaria registrada(codigo " << d.getCodigoDoacao() << ")" << std::endl;
            }
            else if( comando == "DOACAO_ITEM"){
                int quantidade;
                std::string data, item;
                if(!(entrada >> quantidade >> data)){
                    throw std::invalid_argument("Dados invalidos para DOACAO_ITEM.");
                }
                entrada.ignore(1,' ');
                std::getline(entrada,item); // nome do item = resto da linha
                if(quantidade <=0 || data.empty() || item.empty()){
                    throw std::invalid_argument("Quantidade, data ou item invalidos.");
                }
                Doacao d(item, quantidade, data);
                abrigo.registrarDoacao(d);
                saida << "OK: Doacao material registrada (codigo " << d.getCodigoDoacao() << ")" << std::endl;
            }
            else if( comando == "DOACAO_RECIBO"){
                double valor;
                std::string data;
                if(!(entrada >> valor >> data)){
                    throw std::invalid_argument("Dados invalidos para DOACAO_RECIBO.");
                }
                if(valor <=0 || data.empty()){
                    throw std::invalid_argument("Valor ou data invalidos.");
                }
                Doacao d(valor, data);
                abrigo.registrarDoacao(d);
                d.EmitirRecibo(saida);
                saida << "OK: Recibo emitido para doacao codigo " << d.getCodigoDoacao() << std::endl;
            }
            else if(comando == "DOACAO_HIST"){
                RelatorioDoacoes(abrigo).gerar(saida);
                saida << "OK: Historico de doacoes exibido." << std::endl;
            }

            
            //PARTE DE VISITA:
            else if(comando == "VISITA_AGENDAR"){
                int codigo, codigoAnimal;
                std::string data, horario, nome;
    
                if(!(entrada >> codigo >> data >> horario >> codigoAnimal)){
                    throw std::invalid_argument("Dados invalidos para VISITA_AGENDAR.");
                }
                entrada.ignore(1,' ');
                std::getline(entrada,nome);     //nome do visitante = resto da linha
                
                //retorna o status da visita criada("Agendada")
                std::string statusTexto = abrigo.agendarVisita(codigo, nome, data, horario, codigoAnimal);
                saida << "OK: Visita " << codigo <<" agendada( " << statusTexto << ")."<< std::endl;
            }
            else if(comando == "VISITA_CONFIRMAR"){
                int codigo;
                if(!(entrada >> codigo)){
                    throw std::invalid_argument("Codigo invalido para VISITA_CONFIRMAR.");
                }
                abrigo.confirmarVisita(codigo);
                saida << "OK: Visita " << codigo <<" confirmada." << std::endl;
            }
            else if(comando == "VISITA_CANCELAR"){
                int codigo;
                if(!(entrada >> codigo)){
                    throw std::invalid_argument("Codigo invalido para VISITA_CANCELAR.");
                }
                abrigo.cancelarVisita(codigo);
                saida << "OK: Visita " << codigo << " cancelada." << std::endl;
            }
            else if(comando == "VISITA_REALIZAR"){
                int codigo;
                if(!(entrada >> codigo)){
                    throw std::invalid_argument("Codigo invalido para VISITA_REALIZAR.");
                }
                abrigo.realizarVisita(codigo);
                saida << "OK: Visita " << codigo << " marcada como realizada." << std::endl;
            }
            else if (comando == "VISITA_REMARCAR"){
             int codigo;
             std::string novaData, novoHorario;
                if(!(entrada >> codigo >> novaData >> novoHorario)){
                    throw std::invalid_argument("Dados invalidos para VISITA_REMARCAR.");
                }
               abrigo.remarcarVisita(codigo, novaData, novoHorario);
                saida << "OK: Visita " << codigo << " remarcada para " << novaData << " as " << novoHorario << "." << std::endl;  
            }
            
            //PARTE DE RELATORIOS
            //cada relatorio e um objeto temporario cujo gerar() escreve direto na saida
            else if(comando == "RELATORIO_ANIMAIS"){
                RelatorioAnimais(abrigo).gerar(saida);
            }
            else if(comando == "RELATORIO_VISITAS"){
                RelatorioVisitas(abrigo).gerar(saida);
            }
            else if(comando == "RELATORIO_DOACOES"){
                RelatorioDoacoes(abrigo).gerar(saida);
            }
            else if(comando == "RELATORIO_REGISTROS_MEDICOS"){
                RelatorioRegistrosMedicos(abrigo).gerar(saida);
            }
            else if(comando == "RELATORIO_USUARIOS"){
                RelatorioUsuarios(usuarios).gerar(saida);
            }
            else if(comando == "RELATORIO_FUNCIONARIOS"){
                RelatorioFuncionarios(funcionarios).gerar(saida);
            }

            // PARTE DE ADOCAO
            else if(comando=="SOLICITAR_ADOCAO"){
                int codAdocao, codUsuario, codAnimal;
                std::string data;
                
                if(!(entrada >> codAdocao >> codUsuario >> codAnimal >> data)){
                    throw std::invalid_argument("Dados invalidos para SOLICITAR_ADOCAO.");
                }
                // arquivo txt manda o codigo do usuario e aqui esse codigo é convertido no objeto necessario para o metodo
                Usuario* usuario = nullptr;
                for(const std::unique_ptr<Usuario>& u : usuarios){ // const [...]& é obrigatorio aqui por que unique_ptr nao pode ser copiado, entao deve usar o objeto original
                    if(u->getCodigo() == codUsuario) usuario = u.get();
                }
                if(usuario == nullptr) throw RegistroNaoEncontradoException("Usuario", codUsuario);

                abrigo.solicitarAdocao(codAdocao, usuario, codAnimal, data);
                saida << "OK: Adocao " << codAdocao << " registrada (pendente)." <<std::endl;
            }

            else if(comando == "APROVAR_ADOCAO" || comando == "REPROVAR_ADOCAO"){
                int codAdocao, codFuncionario;
                std::string data, justificativa;
                if(!(entrada>> codAdocao >> codFuncionario >> data)){
                    throw std::invalid_argument("Dados invalidos para " + comando + ".");
                }
                // justificativa é obrigatoria, se deixar vazio a justificativa vira o comando seguinte
                entrada.ignore(1, ' ');
                std::getline(entrada, justificativa);

                Adocao& adocao = abrigo.getAdocao(codAdocao);

                Funcionario* funcionario=nullptr;
                for(const std::unique_ptr<Funcionario>& f : funcionarios){
                    if(f->getCodigo()==codFuncionario) funcionario = f.get();
                }
                if(funcionario==nullptr) throw RegistroNaoEncontradoException("Funcionario", codFuncionario);
                
                if(comando == "APROVAR_ADOCAO"){
                    adocao.aprovar(funcionario, data, justificativa);
                    saida << "OK: Adocao " << codAdocao << " aprovada." << std::endl;
                } else {
                    adocao.recusar(funcionario, data, justificativa);
                    saida << "OK: Adocao " << codAdocao << " recusada." << std::endl;
                }
            } 

            else if(comando == "CANCELAR_ADOCAO"){
                int codAdocao;
                if(!(entrada >> codAdocao)){
                    throw std::invalid_argument("Codigo invalido para CANCELAR_ADOCAO.");
                }
                abrigo.getAdocao(codAdocao).cancelarSolicitacao();
                saida << "OK: Adocao " << codAdocao << " cancelada." <<std::endl;
            }

            else if(comando == "CONSULTAR_ADOCAO"){
                int codAdocao;
                if(!(entrada >> codAdocao)){
                    throw std::invalid_argument("Codigo invalido para CONSULTAR_ADOCAO.");
                }
                Adocao& adocao = abrigo.getAdocao(codAdocao);
                saida << "OK: Adocao " << codAdocao << " - status " << adocao.getStatus()
                    << ", animal " << adocao.getAnimal()->getNome()
                    << ", solicitada em " << adocao.getDataSolicitacao() << std::endl;
            }
            // FIM DA PARTE DE ADOCAO
            
            //nao reconheceu nenhum comando
            else {
                std::string resto;
                std::getline(entrada, resto);   //descarta o resto da linha desconhecida
                throw std::invalid_argument("Comando desconhecido: " + comando);
            }
        } catch(const AbrigoException& e){
            saida << "ERRO: " << e.what() << std::endl;
            recuperarEntrada(entrada);
        } catch(const std::exception& e){
            saida << "ERRO: " << e.what() << std::endl;
            recuperarEntrada(entrada);
        }
    }
    saida << "=== FIM MODO HEADLESS ===" << std::endl;
}