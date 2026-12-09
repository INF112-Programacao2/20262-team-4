#include "visita.hpp"
#include "excecoes.hpp"
#include <stdexcept>
#include <ctime>

//funcao auxiliar
//valida uma data no formato padrao, incluindo ano bissexto
static bool dataValida(const std::string& d){
    //checa o formato (dd/mm/aaaa)
    if(d.size() != 10 || d[2] != '/' || d[5] != '/')
        return false;
    
    //checa se so tem digitos (ignora as "/" do formato)
    for(int i = 0; i < 10; i++){
        if(i != 2 && i != 5 && (d[i] < '0' || d[i] > '9')){
            return false;
        }
    }

    //converte para numero
    int dia = std::stoi(d.substr(0, 2));
    int mes = std::stoi(d.substr(3, 2));
    int ano = std::stoi(d.substr(6, 4));

    //limites gerais
    if(ano < 1 || mes < 1 || mes > 12 || dia < 1)
        return false;

    //conferir dias do mes (28, 29, 30 ou 31)
    int maximo;
    if(mes == 2){
        bool bissexto = (ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0;
        maximo = bissexto ? 29 : 28;
    } 
    else if(mes == 4 || mes == 6 || mes == 9 || mes == 11)
        maximo = 30; 
    else
        maximo = 31;
    return dia <= maximo;
}

//funcao auxiliar
//valida um horario no formato padrao
static bool horarioValido(const std::string& h){
    //checa formato (hh:mm)
    if(h.size() != 5 || h[2] != ':') 
        return false;
        //checa se sao so digitos (ignora o ':')
     for(int i = 0; i < 5; i++){
        if( i != 2 && (h[i] < '0' || h[i] > '9') )
            return false;
    }
    //converte para numero
    int hora = std::stoi(h.substr(0, 2));
    int minuto = std::stoi(h.substr(3, 2));

    //00:00 ate 23:59
    return hora <= 23 && minuto <= 59;
}

//funcao auxiliar
//verifica se e uma data no passado
static bool dataNoPassado(const std::string& d){
    int dia = std::stoi(d.substr(0, 2));
    int mes = std::stoi(d.substr(3, 2));
    int ano = std::stoi(d.substr(6, 4));

    std::time_t agora = std::time(nullptr);
    std::tm* hoje = std::localtime(&agora);

    int anoHoje = hoje->tm_year + 1900;
    int mesHoje = hoje->tm_mon + 1;
    int diaHoje = hoje->tm_mday;

    if(ano != anoHoje) return ano < anoHoje;
    if(mes != mesHoje) return mes < mesHoje;
    return dia < diaHoje;      //hoje ainda e permitido
}

//funcoes auxiliares
//verificam horario no passado(do dia atual)
static bool horarioNoPassado(const std::string& h) {
    int hora = std::stoi(h.substr(0, 2));
    int minuto = std::stoi(h.substr(3, 2));

    std::time_t agora = std::time(nullptr);
    std::tm* atual = std::localtime(&agora);

    int minutosAtual = atual->tm_hour * 60 + atual->tm_min;
    int minutosAlvo = hora * 60 + minuto;

    return minutosAlvo < minutosAtual;
}

static bool diaAtual(const std::string& d) {
    int dia = std::stoi(d.substr(0, 2));
    int mes = std::stoi(d.substr(3, 2));
    int ano = std::stoi(d.substr(6, 4));

    std::time_t agora = std::time(nullptr);
    std::tm* atual = std::localtime(&agora);

    return ano == (atual->tm_year + 1900) &&
           mes == (atual->tm_mon + 1) &&
           dia == atual->tm_mday;
}

void Visita::validarData(const std::string& data){
    if(!dataValida(data)){
        throw DadoInvalidoException("Data invalida. Use o formato dd/mm/aaaa.");
    }
    if(dataNoPassado(data)){
        throw DataPassadaException(data);
    }
}

//contrutor de nova visita
Visita::Visita(int Codigo, const std::string& nomeVisitante, const std::string& DataVisita, const std::string& HorarioVisita, Animal* animal): 
_codigo(Codigo), 
_nomeVisitante(nomeVisitante), 
_dataVisita(DataVisita), 
_horarioVisita(HorarioVisita), 
_status(StatusVisita::AGENDADA), 
_animal(animal) 
{
    if(_codigo <= 0){
        throw std::invalid_argument("Codigo de visita invalido.");
    }
    if(_nomeVisitante.size() == 0){
        throw std::invalid_argument("Nome do visitante e obrigatorio.");
    }
    if(!dataValida(_dataVisita)){
        throw std::invalid_argument("Data invalida.");
    }
    if(!horarioValido(_horarioVisita)){
        throw std::invalid_argument("Horario invalido.");
    }
    if(_animal == nullptr){
        throw std::invalid_argument("Animal e obrigatorio para visita");
    }
    if(dataNoPassado(_dataVisita)){
        throw DataPassadaException(_dataVisita);
    }
    if (diaAtual(_dataVisita) && horarioNoPassado(_horarioVisita)) {
        throw DadoInvalidoException("Horario ja passou para a data de hoje.");
    }
}

//construtor para visita ja existente(lida de arquivo)
Visita::Visita(int Codigo, const std::string& nomeVisitante, const std::string& DataVisita, const std::string& HorarioVisita, StatusVisita statusInicial, Animal* animal): 
_codigo(Codigo), 
_nomeVisitante(nomeVisitante), 
_dataVisita(DataVisita), 
_horarioVisita(HorarioVisita), 
_status(statusInicial), 
_animal(animal) 
{
    if(_codigo <= 0){
        throw std::invalid_argument("Codigo de visita invalido.");
    }
    if(_nomeVisitante.size() == 0){
        throw std::invalid_argument("Nome do visitante e obrigatorio.");
    }
    if(!dataValida(_dataVisita)){
        throw std::invalid_argument("Data invalida.");
    }
    if(!horarioValido(_horarioVisita)){
        throw std::invalid_argument("Horario invalido.");
    }
    if (diaAtual(_dataVisita) && horarioNoPassado(_horarioVisita)) {
        throw DadoInvalidoException("Horario ja passou para a data de hoje.");
    }
    if(_animal == nullptr){
        throw std::invalid_argument("Animal e obrigatorio para visita");
    }
}

//AGENDADA -> CONFIRMADA
void Visita::confirmarAgendamento(){
    if(_status == StatusVisita::REALIZADA){
        throw std::invalid_argument("Nao e possivel confirmar uma visita ja realizada.");
    }
    if(_status == StatusVisita::CANCELADA){
        throw std::invalid_argument("Nao e possivel confirmar uma visita cancelada.");
    }
    if(_status == StatusVisita::CONFIRMADA){
        throw std::invalid_argument("A visita ja esta confirmada.");
    }
    _status = StatusVisita::CONFIRMADA;
}

//AGENDADA/CONFIRMADA -> CANCELADA
void Visita::cancelarVisita(){
    if(_status == StatusVisita::REALIZADA){
        throw std::invalid_argument("Nao e possivel cancelar uma visita ja realizada.");
    }
    if(_status == StatusVisita::CANCELADA){
        throw std::invalid_argument("A visita ja esta cancelada.");
    }
    _status = StatusVisita::CANCELADA;
}

//AGENDADA/CONFIRMADA -> REALIXADA
void Visita::marcarComoRealizada(){
    if(_status == StatusVisita::CANCELADA){
        throw std::invalid_argument("Nao e possivel marcar como realizada uma visita cancelada.");
    }
    if(_status == StatusVisita::REALIZADA){
        throw std::invalid_argument("A visita ja esta marcada como realizada.");
    }
    _status = StatusVisita::REALIZADA;
}

void Visita::remarcar(const std::string& novaData, const std::string& novoHorario){
    if(_status == StatusVisita::REALIZADA){
        throw std::invalid_argument("Nao e possivel remarcar uma visita ja realizada.");
    }
    if(_status == StatusVisita::CANCELADA){
        throw std::invalid_argument("Nao e possivel remarcar uma visita cancelada.");
    }
    if(!dataValida(novaData)){
        throw std::invalid_argument("Data invalida.");
    }
    if(dataNoPassado(novaData)){
        throw DataPassadaException(novaData);
    }
    if(!horarioValido(novoHorario)){
        throw std::invalid_argument("Horario invalido.");
    }
    if (diaAtual(_dataVisita) && horarioNoPassado(_horarioVisita)) {
        throw DadoInvalidoException("Horario ja passou para a data de hoje.");
    }
    _dataVisita = novaData;
    _horarioVisita = novoHorario;
}

int Visita::getCodigo() const{
    return _codigo;
}

std::string Visita::getNomeVisitante() const {
    return _nomeVisitante;
}

std::string Visita::getDataVisita() const {
    return _dataVisita;
}

void Visita::setDataVisita(const std::string& novaData){
    if(_status == StatusVisita::REALIZADA){
        throw std::invalid_argument("Nao e possivel alterar a data de uma visita ja realizada.");
    }
    if(_status == StatusVisita::CANCELADA){
        throw std::invalid_argument("Nao e possivel alterar a data de uma visita cancelada.");
    }
    if(!dataValida(novaData)){
        throw std::invalid_argument("Data invalida.");
    }
    if(dataNoPassado(novaData)){
        throw DataPassadaException(novaData);
    }
    if (diaAtual(_dataVisita) && horarioNoPassado(_horarioVisita)) {
        throw DadoInvalidoException("Horario ja passou para a data de hoje.");
    }
    _dataVisita = novaData;
}

std::string Visita::getHorarioVisita() const{
    return _horarioVisita;
}

void Visita::setHorarioVisita(const std::string& novoHorario){
    if(_status == StatusVisita::REALIZADA){
        throw std::invalid_argument("Nao e possivel alterar o horario de uma visita ja realizada.");
    }
    if(_status == StatusVisita::CANCELADA){
        throw std::invalid_argument("Nao e possivel alterar o horario de uma visita cancelada.");
    }
    if(!horarioValido(novoHorario)){
        throw std::invalid_argument("Horario invalido.");
    }
    _horarioVisita = novoHorario;
}

StatusVisita Visita::getStatus() const {
    return _status;
}

//converte o enum para texto, usado em relatorios e mensagens
std::string Visita::getStatusTexto() const{
    switch (_status) {
        case StatusVisita::AGENDADA:   return "Agendada";
        case StatusVisita::CONFIRMADA: return "Confirmada";
        case StatusVisita::REALIZADA:  return "Realizada";
        case StatusVisita::CANCELADA:  return "Cancelada";
    }
    return "";
}

Animal* Visita::getAnimal() const{
    return _animal;
}