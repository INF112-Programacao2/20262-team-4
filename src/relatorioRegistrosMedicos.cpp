#include "relatorioRegistrosMedicos.hpp"
#include <iomanip>

RelatorioRegistrosMedicos::RelatorioRegistrosMedicos(const Abrigo& abrigo) : abrigo(abrigo){}

void RelatorioRegistrosMedicos::gerar(std::ofstream& saida) const{
    const std::vector<RegistroMedico>& registros = abrigo.getRegistrosMedicos();

    if(registros.empty()){
        saida << "Nenhum registro medico encontrado." << std::endl;
        return;
    }

    saida << "========== REGISTROS MEDICOS ==========" << std::endl;

    for(const RegistroMedico& registro : registros){
        saida << "\nCODIGO: " << std::setw(3) << std::setfill('0') << registro.getCodigoRegistro()
              << std::setfill(' ') << std::endl;
        saida << "CODIGO ANIMAL: " << registro.getCodigoAnimal() << std::endl;
        saida << "DATA: " << registro.getData() << std::endl;
        saida << "DESCRICAO: " << registro.getDescricaoTratamento() << std::endl;
    }

    saida << "\nTotal de registros medicos: " << registros.size() << std::endl;
}

