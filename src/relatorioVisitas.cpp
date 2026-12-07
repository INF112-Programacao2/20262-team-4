#include "relatorioVisitas.hpp"
#include "animal.hpp"
#include <vector>

RelatorioVisitas::RelatorioVisitas(const Abrigo& abrigo) : _abrigo(abrigo) {}

void RelatorioVisitas::gerar(std::ofstream& out) const{
    const std::vector<Visita>& visitas = _abrigo.getVisitas();
    //se nao tiver visitas
    if(visitas.empty()){
        out << "Nenhuma visita registrada." << std::endl;
        return;
    }

    out << "========== VISITAS ==========" << std::endl;
    for(unsigned int i = 0; i < visitas.size(); i++){
        out << "\nCODIGO: " << visitas[i].getCodigo() << std::endl;
        out << "VISITANTE: " << visitas[i].getNomeVisitante() << std::endl;
        out << "DATA: " << visitas[i].getDataVisita() << std::endl;
        out << "HORARIO: " << visitas[i].getHorarioVisita() << std::endl;
        out << "STATUS: " << visitas[i].getStatusTexto() << std::endl;

        // se visita esta associada a um animal:
        if(visitas[i].getAnimal() != nullptr){
            out << "ANIMAL: " << visitas[i].getAnimal()->getNome() << std::endl;
        } 
        //se for uma visita geral:
        else {
            out << "TIPO: (visita geral)" << std::endl;
        }
    }
    out << "\nTotal de visitas: " << visitas.size() << std::endl;
}