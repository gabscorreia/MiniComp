# MiniComp — Compilador para a Linguagem MiniLang

![C++17](https://img.shields.io/badge/C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![GCC / G++](https://img.shields.io/badge/GCC%20%2F%20G%2B%2B-A42E2B?style=for-the-badge&logo=gnu&logoColor=white)
![Make](https://img.shields.io/badge/Make-427819?style=for-the-badge&logo=gnu&logoColor=white)
![JFLAP](https://img.shields.io/badge/JFLAP-2B5B84?style=for-the-badge)
![Git](https://img.shields.io/badge/Git-F05032?style=for-the-badge&logo=git&logoColor=white)

## Visão Geral

O **MiniComp** é um compilador e interpretador para a linguagem de programação hipotética **MiniLang**, desenvolvido em **C++** como atividade prática da disciplina de Compiladores.

O projeto aplica conceitos fundamentais de linguagens formais e construção de compiladores, contemplando análise léxica, análise sintática, construção de Árvore Sintática Abstrata (AST), gerenciamento de tabela de símbolos e interpretação dos programas.

O sistema recebe arquivos com código-fonte MiniLang, identifica seus elementos léxicos, verifica a estrutura sintática, constrói a AST e, quando não há erros sintáticos, executa as instruções.

## Arquitetura do Projeto

O processamento de um programa ocorre nas seguintes etapas:

```text
             [ Código-Fonte MiniLang ]
                        |
                        v
               [ Analisador Léxico ]
                        |
                        v
                    [ Tokens ]
                        |
                        v
             [ Analisador Sintático ]
                        |
                        v
            [ Árvore Sintática Abstrata ]
                       [ AST ]
                        |
                        v
               [ Tabela de Símbolos ]
                        |
                        v
                 [ Interpretador ]
                        |
                        v
              [ Execução do Programa ]
                        |
                        v
                 [ Saída / Resultados ]
```

### Componentes

* **Analisador Léxico (Lexer):** reconhece identificadores, números inteiros, palavras reservadas, operadores e delimitadores. Também identifica erros léxicos e suas posições.
* **Analisador Sintático (Parser):** verifica a estrutura gramatical do código-fonte e constrói a representação sintática do programa.
* **Árvore Sintática Abstrata (AST):** representa hierarquicamente os comandos e as expressões reconhecidos pelo analisador sintático.
* **Tabela de Símbolos:** gerencia as variáveis e seus respectivos valores durante a execução.
* **Interpretador:** percorre a AST e executa atribuições, operações aritméticas e relacionais, comandos de leitura e escrita, estruturas condicionais e laços de repetição.

## Funcionalidades

* Reconhecimento e identificação de tokens.
* Tratamento de erros léxicos e sintáticos.
* Modelagem formal da gramática com abordagem LL(1), incluindo conjuntos FIRST e FOLLOW e tabela preditiva.
* Construção de Árvore Sintática Abstrata (AST).
* Gerenciamento de tabela de símbolos.
* Operações aritméticas e relacionais.
* Comandos de atribuição, leitura (`read`) e escrita (`write`).
* Estruturas condicionais (`if`, `then` e `else`).
* Laços de repetição (`while` e `do`).
* Tratamento de divisão e módulo por zero.
* Validação por meio de testes funcionais e semânticos.

## Sintaxe da MiniLang

A sintaxe oficial de programa utiliza a palavra reservada `program`, seguida pelo identificador, dois-pontos e bloco delimitado por `begin` e `end`. O programa termina com ponto final.

Exemplo:

```minilang
program exemplo:
begin
    a = 10;
    b = 20;

    if a < b then
    begin
        write(a + b)
    end;

    while a < 12 do
    begin
        a = a + 1
    end;

    write(a)
end.
```

### Comandos disponíveis

| Comando | Descrição |
| :--- | :--- |
| `a = 10` | Atribuição de valores |
| `read(a)` | Leitura de dados |
| `write(a)` | Exibição de resultados |
| `if ... then` | Estrutura condicional |
| `else` | Alternativa da condicional |
| `while ... do` | Estrutura de repetição |

As instruções são separadas por ponto e vírgula (`;`). A última instrução de um bloco pode ser encerrada diretamente pelo delimitador do bloco.

Além da sintaxe oficial, o compilador mantém compatibilidade com a estrutura anterior de blocos delimitados por chaves (`{}`).

## Tecnologias e Ferramentas

| Tecnologia | Aplicação |
| :--- | :--- |
| **C++17** | Implementação do compilador e interpretador |
| **GCC / G++** | Compilação do código-fonte |
| **Make** | Automação da compilação e dos testes |
| **JFLAP** | Modelagem de autômatos e gramáticas |
| **Git / GitHub** | Versionamento e gerenciamento do código |

## Estrutura do Projeto

```text
MiniComp/
│
├── docs/
├── src/
│   ├── main.cpp
│   ├── lexer.cpp
│   ├── parser.cpp
│   ├── ast.cpp
│   ├── interpreter.cpp
│   └── symbol_table.cpp
│
├── include/
│   ├── lexer.h
│   ├── parser.h
│   ├── ast.h
│   ├── interpreter.h
│   └── symbol_table.h
│
├── jflap/
├── tests/
│   ├── valid/
│   ├── invalid/
│   └── semantic/
│
├── Makefile
├── README.md
└── .gitignore
```

## Compilação e Execução

### Pré-requisitos

* Compilador GCC/G++ com suporte a C++17.
* GNU Make.
* Terminal compatível com os comandos do `Makefile`.

### Compilar o projeto

Na raiz do projeto, execute:

```bash
make
```

### Executar os testes

Para limpar builds anteriores, recompilar e rodar os testes automatizados da tabela de símbolos e do interpretador:

```bash
make clean && make test
```

### Executar um programa MiniLang

Após a compilação, execute:

```bash
./mincomp caminho/do/arquivo.min
```

Exemplo:

```bash
./mincomp tests/valid/teste_sintaxe_oficial.min
```

O programa realiza a análise léxica e sintática, apresenta a AST gerada e, se não houver erros sintáticos, inicia a interpretação.

### Verificar sem executar

Para realizar a análise léxica e sintática sem executar as instruções do programa, utilize:

```bash
./mincomp --check caminho/do/arquivo.min
```

## Testes e Validação

O projeto possui testes organizados por finalidade:

* **Valid:** programas que verificam construções válidas da linguagem.
* **Invalid:** programas utilizados para verificar a identificação de erros.
* **Semantic:** casos destinados à validação de situações semânticas, como divisão por zero, módulo por zero e entrada negativa.

Também são realizados testes automatizados para verificar o funcionamento da tabela de símbolos e do interpretador.

## Documentação Técnica

A documentação do projeto contempla a especificação da MiniLang, a definição dos elementos léxicos, a modelagem gramatical, os conjuntos FIRST e FOLLOW, a tabela preditiva, os autômatos desenvolvidos no JFLAP, as decisões de implementação e os resultados dos testes.

Os arquivos de modelagem formal documentam a etapa de elaboração da gramática. A implementação também recebeu adaptações para contemplar a sintaxe oficial da linguagem, preservando a compatibilidade com a estrutura anterior.

## Objetivo Acadêmico

O **MiniComp** foi desenvolvido como atividade prática da disciplina de **Compiladores**, com o objetivo de aplicar conceitos de linguagens formais, autômatos finitos, gramáticas livres de contexto, análise léxica e sintática, construção de árvores sintáticas abstratas, estruturas de dados e interpretação semântica.

O projeto integra os fundamentos teóricos estudados na disciplina à implementação prática de um compilador, com organização modular, documentação técnica, testes e versionamento.
