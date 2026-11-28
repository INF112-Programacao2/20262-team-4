#include <stdexcept>
#include <string>
#include <vector>
#include "headless.hpp"
#include "registroMedico.hpp"
#include "doacao.hpp"
#include "visita.hpp"

static int buscarPosicaoVisita(const std::vector<Visita>& visitas, int codigo){
    int posicaoEncontrada = -1;
    for(int i = 0; i < (int)visitas.size(); i++){
        if(visitas[i].getCodigo() == codigo){
            posicaoEncontrada = i;
            break;
        }
    }
    if(posicaoEncontrada == -1){
        throw std::invalid_argument("Visita nao encontrada.");
    }
    return posicaoEncontrada;
}

void Headless::executar(std::ifstream& entrada, std::ofstream& saida){
    std::string comando;
    std::vector<Visita> visitas;

    saida << "== MODO HEADLESS ==" << std::endl;

    while(entrada >> comando){
        try{
            if(comando == "STATUS"){
                saida << "OK: Sistema ativo." << std::endl;
            } 
            //PARTE DE CADASTRO DE ANIMAIS:
            else if (comando == "CAD_CAO"){
                std::string nome, raca;
                int idade;
                if(!(entrada >> nome >> raca >> idade)){
                    throw std::invalid_argument("Dados invalidos para CAD_CAO");
                }
                saida << "OK: Cao " << nome << " (" << raca << ", " << idade << " anos)" << std::endl;
            } 
            //PARTE DE REGISTRO MEDICO:
            else if(comando == "REG_MED"){
                int codAnimal;
                std::string data, descricao;
                if(!(entrada >> codAnimal >> data)){
                    throw std::invalid_argument("Dados invalidos para REG_MED.");
                }
                entrada.ignore(1,' ');
                std::getline(entrada, descricao);
                    if(descricao.empty()){
                        throw std::invalid_argument("Descricao vazia para REG_MED.");
                    }
                    RegistroMedico reg(codAnimal, descricao, data);
                    reg.salvarRegistroClinico();
                    saida << "OK: Registro medico salvo para animal " << codAnimal << std::endl;
            }
            else if(comando == "VER_MED"){
                int codAnimal;
                if(!(entrada >> codAnimal)){
                    throw std::invalid_argument("Codigo de animal invalido.");
                }
                RegistroMedico::exibirRegistro(codAnimal);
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
                d.RegistrarContribuicao();
                saida << "OK: Doacao monetaria registrada(codigo " << d.getCodigoDoacao() << ")" << std::endl;
            }
            else if( comando == "DOACAO_ITEM"){
                int quantidade;
                std::string data, item;
                if(!(entrada >> quantidade >> data)){
                    throw std::invalid_argument("Dados invalidos para DOACAO_ITEM.");
                }
                entrada.ignore(1,' ');
                std::getline(entrada,item);
                if(quantidade <=0 || data.empty() || item.empty()){
                    throw std::invalid_argument("Quantidade, data ou item invalidos.");
                }
                Doacao d(item, quantidade, data);
                d.RegistrarContribuicao();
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
                d.RegistrarContribuicao();
                d.EmitirRecibo();
                saida << "OK: Recibo emitido para doacao codigo " << d.getCodigoDoacao() << std::endl;
            }
            else if(comando == "DOACAO_HIST"){
                Doacao::VisualizarHistorico();
                saida << "OK: Historico de doacoes exibido." << std::endl;
            }
            //PARTE DE VISITA:
            else if(comando == "VISITA_AGENDAR"){
                int codigo;
                std::string data, horario, nome;
                if(!(entrada >> codigo >> data >> horario)){
                    throw std::invalid_argument("Dados invalidos para VISITA_AGENDAR.");
                }
                entrada.ignore(1,' ');
                std::getline(entrada,nome);
                Visita v(codigo, nome, data, horario, nullptr);
                visitas.push_back(v);
                saida << "OK: Visita " << v.getCodigo() <<" agendada( " << v.getStatusTexto() << ")."<< std::endl;
            }
            else if(comando == "VISITA_CONFIRMAR"){
                int codigo;
                if(!(entrada >> codigo)){
                    throw std::invalid_argument("Codigo invalido para VISITA_CONFIRMAR.");
                }
                int posicaoEncontrada = buscarPosicaoVisita(visitas, codigo);
                visitas[posicaoEncontrada].confirmarAgendamento();
                saida << "OK: Visita " << codigo <<" confirmada." << std::endl;
            }
            else if(comando == "VISITA_CANCELAR"){
                int codigo;
                if(!(entrada >> codigo)){
                    throw std::invalid_argument("Codigo invalido para VISITA_CANCELAR.");
                }
                int posicaoEncontrada = buscarPosicaoVisita(visitas, codigo);
                visitas[posicaoEncontrada].cancelarVisita();
                saida << "OK: Visita " << codigo << " cancelada." << std::endl;
            }
            else if(comando == "VISITA_REALIZAR"){
                int codigo;
                if(!(entrada >> codigo)){
                    throw std::invalid_argument("Codigo invalido para VISITA_REALIZAR.");
                }
                int posicaoEncontrada = buscarPosicaoVisita(visitas, codigo);
                visitas[posicaoEncontrada].marcarComoRealizada();
                saida << "OK: Visita " << codigo << " marcada como realizada." << std::endl;
            }
            else if (comando == "VISITA_REMARCAR"){
             int codigo;
             std::string novaData, novoHorario;
                if(!(entrada >> codigo >> novaData >> novoHorario)){
                    throw std::invalid_argument("Dados invalidos para VISITA_REMARCAR.");
                }
               int posicaoEncontrada = buscarPosicaoVisita(visitas, codigo);
                visitas[posicaoEncontrada].setDataVisita(novaData);
                visitas[posicaoEncontrada].setHorarioVisita(novoHorario);
                saida << "OK: Visita " << codigo << " remarcada para " << novaData << " as " << novoHorario << "." << std::endl;  
            }
            else {
                throw std::invalid_argument("Comando desconhecido: " + comando);
            }
        } catch(const std::exception& e){
            saida << "ERRO: " << e.what() << std::endl;
            if(entrada.fail()){
                entrada.clear();
                std::string lixo;
                std::getline(entrada, lixo);
            }
        }
    }

    saida << "=== FIM MODO HEADLESS ===" << std::endl;
}