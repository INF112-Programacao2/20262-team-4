# 🐾 Gerenciador de Abrigo de Animais

Sistema desenvolvido para auxiliar abrigos na organização do cuidado e da adoção de animais, como trabalho de Programação Orientada a Objetos (INF 112) na Universidade Federal de Viçosa (2026/2).

## 📑 Sumário

- [Sobre o projeto](#-sobre-o-projeto)
- [Objetivo](#-objetivo)
- [Como funciona](#-como-funciona)
- [Como compilar e executar](#-como-compilar-e-executar)
- [Integrantes](#-integrantes)

## 📖 Sobre o projeto

O Gerenciador de Abrigo de Animais é um sistema de gerenciamento voltado a abrigos. Ele atende a dois perfis de utilização: o **funcionário**, responsável pela administração do abrigo, e o **usuário**, pessoa interessada em adotar um animal ou apoiar a instituição.

## 🎯 Objetivo

**Objetivo geral:** desenvolver um sistema que centralize a gestão de um abrigo de animais e o processo de adoção.

**Objetivos específicos:**

- Organizar o cadastro dos animais e o histórico de cuidados médicos de cada um;
- Facilitar a busca por animais disponíveis e o agendamento de visitas;
- Estruturar o processo de solicitação e avaliação de adoções;
- Registrar as doações recebidas e disponibilizar relatórios das contribuições.

## 📐 Diagrama de Classes

```mermaid
classDiagram
    direction TB

    class Pessoa {
        <<abstract>>
        #int codigo
        #string nome
        #string endereco
        #string telefone
        +atualizarCadastro()
        +exibirMenu()*
        +executarOpcao()*
    }
    class Usuario {
        -vector~int~ favoritos
        +buscarAnimal()
        +adicionarFavorito()
        +removerFavorito()
        +consultarFavoritos()
        +agendarVisita()
        +cancelarVisita()
        +fazerDoacao()
        +fazerDoacaoMaterial()
        +solicitarAdocao()
        +consultarSolicitacoes()
        +cancelarSolicitacao()
    }
    class Funcionario {
        +cadastrarGato()
        +cadastrarCao()
        +mudarStatusAnimal()
        +registrarAtendimentoMedico()
        +consultarVisitasAgendadas()
        +avaliarAdocao()
        +gerarRelatorioDoacoes()
    }

    class Animal {
        <<abstract>>
        -int codigo
        -string nome
        -string raca
        -int idade
        -string porte
        -string genero
        -string caracteristicaPrincipal
        -string status
        +getEspecie()*
        +fornecerDados()
        +atualizarStatus()
        +estaDisponivelParaAdocao()
    }
    class Gato {
        -bool conviveComOutrosGatos
        +getEspecie()
        +fornecerDados()
    }
    class Cao {
        -bool adestrado
        +getEspecie()
        +fornecerDados()
    }

    class Visita {
        -int codigo
        -string nomeVisitante
        -string dataVisita
        -string horarioVisita
        -StatusVisita status
        +confirmarAgendamento()
        +cancelarVisita()
        +marcarComoRealizada()
        +remarcar()
    }
    class StatusVisita {
        <<enumeration>>
        AGENDADA
        CONFIRMADA
        REALIZADA
        CANCELADA
    }
    class Adocao {
        -int codigo
        -string dataSolicitacao
        -string dataAvaliacao
        -string status
        -string justificativa
        +registrarSolicitacao()
        +aprovar()
        +recusar()
        +cancelarSolicitacao()
    }
    class Doacao {
        -static int codigo
        -int codigoDoacao
        -bool monetaria
        -double valor
        -string item
        -int quantidade
        -string data
        +isMonetaria() bool
        +ValidarData()
        +ValidarValor()
        +ValidarItem()
        +ValidarQuantidade()
        +EmitirRecibo() 
    }
    class RegistroMedico {
        -static int codigo
        -int codigoRegistro
        -int codigoAnimal
        -string descricaoTratamento
        -string data
        +ValidarDescricao()
        +ValidarData()
    }

    class Abrigo {
        -vector~Animal~ animais
        -vector~Visita~ visitas
        -vector~Adocao~ adocoes
        -vector~Doacao~ doacoes
        -vector~RegistroMedico~ registrosMedicos
        +cadastrarGato()
        +cadastrarCao()
        +agendarVisita()
        +solicitarAdocao()
        +registrarDoacao()
        +registrarRegistroMedico()
    }

    class Relatorio {
        <<abstract>>
        +gerar()*
        +gerarArquivo()
    }
    class RelatorioAnimais {
        +gerar()
    }
    class RelatorioVisitas {
        +gerar()
    }
    class RelatorioDoacoes {
        +gerar()
    }
    class RelatorioRegistrosMedicos {
        +gerar()
    }
    class RelatorioUsuarios {
        +gerar()
    }
    class RelatorioFuncionarios {
        +gerar()
    }

    class Menu {
        -vector~Usuario~ usuarios
        -vector~Funcionario~ funcionarios
        +executar()
        +opcoesUsuario()
        +opcoesFuncionario()
    }
    class Headless {
        +executar()$
    }

    %% Herança
    Pessoa <|-- Usuario
    Pessoa <|-- Funcionario
    Animal <|-- Gato
    Animal <|-- Cao
    Relatorio <|-- RelatorioAnimais
    Relatorio <|-- RelatorioVisitas
    Relatorio <|-- RelatorioDoacoes
    Relatorio <|-- RelatorioRegistrosMedicos
    Relatorio <|-- RelatorioUsuarios
    Relatorio <|-- RelatorioFuncionarios

    %% Abrigo
    Abrigo "1" *-- "0..*" Animal
    Abrigo "1" *-- "0..*" Visita
    Abrigo "1" *-- "0..*" Adocao
    Abrigo "1" *-- "0..*" Doacao
    Abrigo "1" *-- "0..*" RegistroMedico

    %% Associações
    Visita --> StatusVisita
    Visita "0..*" --> "1" Animal
    Adocao "0..*" --> "1" Usuario : solicitante
    Adocao "0..*" --> "0..1" Funcionario : avaliador
    Adocao "0..*" --> "1" Animal

    %% Dependências
    Usuario ..> Animal : favoritos (codigos)
    Usuario ..> Abrigo
    Funcionario ..> Abrigo
    RegistroMedico ..> Animal : paciente

    %% Relatórios
    RelatorioAnimais ..> Abrigo
    RelatorioVisitas ..> Abrigo
    RelatorioDoacoes ..> Abrigo
    RelatorioRegistrosMedicos ..> Abrigo
    RelatorioUsuarios ..> Usuario
    RelatorioFuncionarios ..> Funcionario

    %% Interface
    Menu *-- Abrigo
    Menu "1" *-- "0..*" Usuario
    Menu "1" *-- "0..*" Funcionario
    Menu ..> Relatorio
    Pessoa ..> Menu : executarOpcao
    Headless ..> Abrigo
    Headless ..> Relatorio
```

## 🔄 Como funciona

### 🐕 Jornada de quem quer adotar

1. **Buscar:** a pessoa procura animais por características, como espécie, porte e idade.
2. **Favoritar:** guarda até 5 animais de que gostou para comparar depois.
3. **Visitar:** agenda uma visita para conhecer o animal pessoalmente.
4. **Solicitar a adoção:** envia o pedido para análise da equipe.
5. **Acompanhar:** a equipe avalia o pedido e registra o resultado com uma justificativa.

### 📋 Rotina da equipe do abrigo

- Cadastra cada animal que chega e mantém seu status atualizado (por exemplo, disponível ou adotado).
- Registra os atendimentos médicos, mantendo um histórico de tratamento de cada animal.
- Consulta as visitas agendadas para se organizar.
- Avalia os pedidos de adoção.
- Acompanha as doações e gera relatórios das contribuições recebidas.

## ⚙️ Como compilar e executar

### 📋 Requisitos
- Compilador `g++` com suporte a C++14
- `make`
- `git` (necessário apenas para clonar o repositório)
- Linux ou Windows com WSL

### 💾 Obter o código
**Clonar com o Git**
```bash
git clone https://github.com/INF112-Programacao2/20262-team-4.git
cd 20262-team-4
```

### 🧩 Compilar
Na pasta raíz do projeto, execute:

```bash
make
```

O executável é gerado em "build/abrigo".

### 💻 Modo interativo
Execute o trecho abaixo na raíz do projeto:
```bash
make run
```

O programa abre um menu no terminal. Escolha uma opção digitando o número correspondente.

### 🤖 Modo headless
Nesse modo, o programa lê os comando de um arquivo de texto de entrada, executa um por linha e escreve o seu resultado em um arquivo de saída.

Na raíz do projeto, execute:

```bash
make run ARGS="--headless tests/entrada.txt saida.txt"
```

Ou, depois de compilar:
```bash
./build/abrigo --headless tests/entrada.txt saida.txt
```

### 📄 Formato do arquivo de entrada (headless)
O arquivo de texto deve ter um comando por linha, com os valores (parâmetros) separados por espaço. Os campos de texto (nome, descrição, justificativa) vão por último.

**Tipos dos valores**  

`codigo`, `codAnimal`, `codigoAnimal`, `codUsuario`, `codFuncionario`, `codAdocao`: número inteiro  
`idade`, `quantidade`: número inteiro  
`adestradoInt`: `1` (adestrado) ou `0` (não adestrado)  
`valor`: número decimal com ponto (ex.: `150.50`)  
`data`, `novaData`: texto no formato `dd/mm/aaaa`  
`horario`, `novoHorario`: texto no formato `hh:mm`  
`genero`: uma palavra, `Macho` ou `Femea`  
`porte`: uma palavra, `Pequeno`, `Medio` ou `Grande`  
`raca`, `caracteristica`, `telefone`, `endereco`: uma palavra só, sem espaços  
`status`, `novoStatus`: entre aspas, `"Disponivel"`, `"Em tratamento"`, `"Em processo de adocao"` ou `"Adotado"`  
`nome`, `descricao`, `item`, `justificativa`: texto livre, sempre o último valor da linha  

**Comandos disponíveis e seus respectivos parâmetros**

`CAD_CAO codigo idade porte genero "status" adestradoInt raca caracteristica nome`  
`CAD_GATO codigo idade porte genero "status" raca caracteristica nome`  
`CAD_USUARIO codigo telefone endereco nome`  
`CAD_FUNC codigo telefone endereco nome`  

`ANIMAL_DISPONIVEL codigo`  
`ANIMAL_STATUS codigo "novoStatus"`  
`ANIMAL_ADESTRADO codigo adestradoInt`  

`VISITA_AGENDAR codigo data horario codigoAnimal nome`  
`VISITA_CONFIRMAR codigo`  
`VISITA_REALIZAR codigo`  
`VISITA_REMARCAR codigo novaData novoHorario`  
`VISITA_CANCELAR codigo`  

`DOACAO_MONETARIA valor data`  
`DOACAO_ITEM quantidade data item`  
`DOACAO_RECIBO valor data`  
`DOACAO_HIST`  

`REG_MED codAnimal data descricao`  
`VER_MED codAnimal`  

`STATUS`  
`RELATORIO_ANIMAIS`  
`RELATORIO_VISITAS`  
`RELATORIO_DOACOES`  
`RELATORIO_REGISTROS_MEDICOS`  

`SOLICITAR_ADOCAO codAdocao codUsuario codAnimal data`  
`APROVAR_ADOCAO codAdocao codFuncionario data justificativa`  
`REPROVAR_ADOCAO codAdocao codFuncionario data justificativa`  
`CANCELAR_ADOCAO codAdocao`  
`CONSULTAR_ADOCAO codAdocao`  

Observação: comandos que falham são registrados no arquivo de saída com o prefixo `ERRO:`.

## 👥 Integrantes

| Nome | Matrícula |
|---|---|
| Jheniffer | 124688 |
| Júlia | 124669 |
| Raiany | 120590 |
| Thaisa | 124687 |
| Vivian | 122312 |

Universidade Federal de Viçosa — Gerenciador de Abrigo de Animais — 2026/2
