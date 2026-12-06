# 🐾 Gerenciador de Abrigo de Animais

Sistema desenvolvido para auxiliar abrigos na organização do cuidado e da adoção de animais, como trabalho de Programação Orientada a Objetos (INF 112) na Universidade Federal de Viçosa (2026/2).

## 📑 Sumário

- [Sobre o projeto](#-sobre-o-projeto)
- [Objetivo](#-objetivo)
- [Como funciona](#-como-funciona)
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
        #string nome
        #string endereco
        #string telefone
        #int codigo
        +atualizarCadastro()
        +exibirMenu()*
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
        +solicitarAdocao()
        +consultarSolicitacoes()
        +cancelarSolicitacao()
    }
    class Funcionario {
        +cadastrarGato()
        +cadastrarCao()
        +mudarStatusAnimal()
        +gerarRelatorioDoacoes()
        +registrarAtendimentoMedico()
        +consultarVisitasAgendadas()
        +avaliarAdocao()
    }

    class Animal {
        -int codigo
        -string nome
        -string especie
        -string raca
        -int idade
        -string porte
        -string caracteristicaPrincipal
        -string status
        +fornecerDados()
        +atualizarStatus()
        +estaDisponivelParaAdocao()
    }
    class Gato
    class Cao {
        -bool adestrado
    }

    class Doacao {
        -int codigoDoacao
        -double valor
        -string item
        -int quantidade
        -string data
        +registrarContribuicao()
        +emitirRecibo()
        +visualizarHistorico()$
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
    class RegistroMedico {
        -int codigoRegistro
        -string descricaoTratamento
        -string data
        +salvarRegistroClinico()
        +exibirRegistro()$
    }
    class Abrigo {
        -vector~Animal~ animais
        -vector~Visita~ visitas
        -vector~Adocao~ adocoes
        +cadastrarGato()
        +cadastrarCao()
        +agendarVisita()
        +solicitarAdocao()
    }
    class Relatorio {
        <<abstract>>
        +gerar()*
        +gerarArquivo()
    }

    Pessoa <|-- Usuario
    Pessoa <|-- Funcionario
    Animal <|-- Gato
    Animal <|-- Cao

    Abrigo "1" *-- "0..*" Animal
    Abrigo "1" *-- "0..*" Visita
    Abrigo "1" *-- "0..*" Adocao

    Usuario "1" --> "0..5" Animal : favoritos
    Usuario ..> Doacao : faz
    Usuario ..> Visita : agenda
    Adocao "0..*" --> "1" Usuario : solicitante
    Adocao "0..*" --> "0..1" Funcionario : avaliador
    Adocao "0..*" --> "1" Animal
    Visita "0..*" --> "0..1" Animal
    Funcionario ..> RegistroMedico : registra
    RegistroMedico ..> Animal : paciente
    Relatorio ..> Abrigo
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

## 👥 Integrantes

| Nome | Matrícula |
|---|---|
| Jheniffer | 124688 |
| Júlia | 124669 |
| Raiany | 120590 |
| Thaisa | 124687 |
| Vivian | 122312 |

Universidade Federal de Viçosa — Gerenciador de Abrigo de Animais — 2026/2
