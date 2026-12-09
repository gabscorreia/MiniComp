# Gramática LL(1) da MiniLang

## 1. Contextualização

Este documento apresenta a modelagem formal inicial da gramática da linguagem MiniLang, desenvolvida com base na estrutura de blocos delimitados por chaves (`{}`).

A modelagem contempla as produções gramaticais, os conjuntos FIRST e FOLLOW e a tabela preditiva LL(1), utilizados para estudar e documentar a estrutura sintática da linguagem.

Durante o desenvolvimento do projeto, a implementação do MiniComp foi ampliada para reconhecer também a sintaxe oficial da MiniLang, que utiliza a declaração `program`, os delimitadores `begin` e `end` e o ponto final para encerrar o programa.

Portanto, este documento distingue a modelagem formal inicial das adaptações realizadas posteriormente na implementação.

## 2. Gramática formal inicial

### Símbolo inicial

`<program>`

### Produções

```text
<program> -> <block> EndOfFile

<block> -> LeftBrace <stmt_list> RightBrace

<stmt_list> -> <statement> <stmt_list>
             | ε

<statement> -> <assignment>
             | <read_stmt>
             | <write_stmt>
             | <if_stmt>
             | <while_stmt>

<assignment> -> Identifier Assign <expr> Semicolon

<read_stmt> -> KwRead LeftParen Identifier RightParen Semicolon

<write_stmt> -> KwWrite LeftParen <expr> RightParen Semicolon

<if_stmt> -> KwIf LeftParen <condition> RightParen
             KwThen <block> <else_opt>

<else_opt> -> KwElse <block>
            | ε

<while_stmt> -> KwWhile LeftParen <condition> RightParen
                KwDo <block>

<condition> -> <expr> <relop> <expr>

<relop> -> Less
          | LessEqual
          | Greater
          | GreaterEqual
          | Equal
          | NotEqual

<expr> -> <term> <expr_tail>

<expr_tail> -> Plus <term> <expr_tail>
             | Minus <term> <expr_tail>
             | ε

<term> -> <factor> <term_tail>

<term_tail> -> Star <factor> <term_tail>
             | Slash <factor> <term_tail>
             | Percent <factor> <term_tail>
             | ε

<factor> -> Number
          | Identifier
          | LeftParen <expr> RightParen
```

## 3. Conjuntos FIRST

Os conjuntos FIRST representam os terminais que podem iniciar as cadeias derivadas de cada não terminal.

| Não terminal | FIRST |
|---|---|
| `<program>` | { LeftBrace } |
| `<block>` | { LeftBrace } |
| `<stmt_list>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile, ε } |
| `<statement>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile } |
| `<assignment>` | { Identifier } |
| `<read_stmt>` | { KwRead } |
| `<write_stmt>` | { KwWrite } |
| `<if_stmt>` | { KwIf } |
| `<else_opt>` | { KwElse, ε } |
| `<while_stmt>` | { KwWhile } |
| `<condition>` | { Number, Identifier, LeftParen } |
| `<relop>` | { Less, LessEqual, Greater, GreaterEqual, Equal, NotEqual } |
| `<expr>` | { Number, Identifier, LeftParen } |
| `<expr_tail>` | { Plus, Minus, ε } |
| `<term>` | { Number, Identifier, LeftParen } |
| `<term_tail>` | { Star, Slash, Percent, ε } |
| `<factor>` | { Number, Identifier, LeftParen } |

## 4. Conjuntos FOLLOW

Os conjuntos FOLLOW representam os terminais que podem aparecer imediatamente após os não terminais em uma derivação.

| Não terminal | FOLLOW |
|---|---|
| `<program>` | { EndOfFile } |
| `<block>` | { EndOfFile, KwElse, Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace } |
| `<stmt_list>` | { RightBrace } |
| `<statement>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace } |
| `<assignment>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace } |
| `<read_stmt>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace } |
| `<write_stmt>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace } |
| `<if_stmt>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace } |
| `<else_opt>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace } |
| `<while_stmt>` | { Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace } |
| `<condition>` | { RightParen } |
| `<relop>` | { Number, Identifier, LeftParen } |
| `<expr>` | { Semicolon, RightParen, Less, LessEqual, Greater, GreaterEqual, Equal, NotEqual } |
| `<expr_tail>` | { Semicolon, RightParen, Less, LessEqual, Greater, GreaterEqual, Equal, NotEqual } |
| `<term>` | { Plus, Minus, Semicolon, RightParen, Less, LessEqual, Greater, GreaterEqual, Equal, NotEqual } |
| `<term_tail>` | { Plus, Minus, Semicolon, RightParen, Less, LessEqual, Greater, GreaterEqual, Equal, NotEqual } |
| `<factor>` | { Star, Slash, Percent, Plus, Minus, Semicolon, RightParen, Less, LessEqual, Greater, GreaterEqual, Equal, NotEqual } |

## 5. Verificação LL(1)

A gramática formal inicial foi estruturada para permitir a análise sintática com um único símbolo de antecipação (*lookahead*).

As alternativas de `<statement>` possuem conjuntos FIRST disjuntos. O mesmo ocorre em `<factor>`, `<expr_tail>`, `<term_tail>` e `<else_opt>`.

Nas produções que possuem alternativa ε, seus conjuntos FIRST não vazios são disjuntos dos respectivos conjuntos FOLLOW.

Dessa forma, a modelagem formal apresentada possui as características de uma gramática LL(1), permitindo a construção de uma tabela preditiva sem conflitos entre as alternativas consideradas.

O parser implementado no projeto utiliza descida recursiva (*Top-Down*). A tabela preditiva LL(1) é apresentada como documentação formal da gramática, não como uma tabela consultada diretamente pelo código.

## 6. Tabela Preditiva LL(1)

A tabela abaixo apresenta as produções selecionadas para cada combinação de não terminal e token de antecipação (*lookahead*). As combinações não listadas representam entradas de erro.

| Não terminal | Lookahead | Produção selecionada |
|---|---|---|
| `<program>` | LeftBrace | `<program> -> <block> EndOfFile` |
| `<block>` | LeftBrace | `<block> -> LeftBrace <stmt_list> RightBrace` |
| `<stmt_list>` | Identifier, KwRead, KwWrite, KwIf, KwWhile | `<stmt_list> -> <statement> <stmt_list>` |
| `<stmt_list>` | RightBrace | `<stmt_list> -> ε` |
| `<statement>` | Identifier | `<statement> -> <assignment>` |
| `<statement>` | KwRead | `<statement> -> <read_stmt>` |
| `<statement>` | KwWrite | `<statement> -> <write_stmt>` |
| `<statement>` | KwIf | `<statement> -> <if_stmt>` |
| `<statement>` | KwWhile | `<statement> -> <while_stmt>` |
| `<assignment>` | Identifier | `<assignment> -> Identifier Assign <expr> Semicolon` |
| `<read_stmt>` | KwRead | `<read_stmt> -> KwRead LeftParen Identifier RightParen Semicolon` |
| `<write_stmt>` | KwWrite | `<write_stmt> -> KwWrite LeftParen <expr> RightParen Semicolon` |
| `<if_stmt>` | KwIf | `<if_stmt> -> KwIf LeftParen <condition> RightParen KwThen <block> <else_opt>` |
| `<else_opt>` | KwElse | `<else_opt> -> KwElse <block>` |
| `<else_opt>` | Identifier, KwRead, KwWrite, KwIf, KwWhile, RightBrace | `<else_opt> -> ε` |
| `<while_stmt>` | KwWhile | `<while_stmt> -> KwWhile LeftParen <condition> RightParen KwDo <block>` |
| `<condition>` | Number, Identifier, LeftParen | `<condition> -> <expr> <relop> <expr>` |
| `<relop>` | Less | `<relop> -> Less` |
| `<relop>` | LessEqual | `<relop> -> LessEqual` |
| `<relop>` | Greater | `<relop> -> Greater` |
| `<relop>` | GreaterEqual | `<relop> -> GreaterEqual` |
| `<relop>` | Equal | `<relop> -> Equal` |
| `<relop>` | NotEqual | `<relop> -> NotEqual` |
| `<expr>` | Number, Identifier, LeftParen | `<expr> -> <term> <expr_tail>` |
| `<expr_tail>` | Plus | `<expr_tail> -> Plus <term> <expr_tail>` |
| `<expr_tail>` | Minus | `<expr_tail> -> Minus <term> <expr_tail>` |
| `<expr_tail>` | Semicolon, RightParen, Less, LessEqual, Greater, GreaterEqual, Equal, NotEqual | `<expr_tail> -> ε` |
| `<term>` | Number, Identifier, LeftParen | `<term> -> <factor> <term_tail>` |
| `<term_tail>` | Star | `<term_tail> -> Star <factor> <term_tail>` |
| `<term_tail>` | Slash | `<term_tail> -> Slash <factor> <term_tail>` |
| `<term_tail>` | Percent | `<term_tail> -> Percent <factor> <term_tail>` |
| `<term_tail>` | Plus, Minus, Semicolon, RightParen, Less, LessEqual, Greater, GreaterEqual, Equal, NotEqual | `<term_tail> -> ε` |
| `<factor>` | Number | `<factor> -> Number` |
| `<factor>` | Identifier | `<factor> -> Identifier` |
| `<factor>` | LeftParen | `<factor> -> LeftParen <expr> RightParen` |

### Verificação da tabela

Cada combinação de não terminal e lookahead apresentada possui no máximo uma produção selecionada.

As produções alternativas não apresentam conflitos nas entradas da tabela. Portanto, a tabela preditiva documenta a característica LL(1) da gramática formal inicial.

EOF é o marcador de fim de arquivo e é consumido após a análise de `<block>`, conforme a produção inicial.

## 7. Sintaxe oficial reconhecida pela implementação

Posteriormente à modelagem formal inicial, o compilador foi adaptado para reconhecer a estrutura oficial de programa da MiniLang.

A estrutura geral é:

```text
program identificador:
begin
    comandos
end.
```

Nessa estrutura:

- `program` inicia a declaração do programa.
- O identificador representa o nome do programa.
- `:` separa o cabeçalho do bloco.
- `begin` inicia o bloco de comandos.
- `end` encerra o bloco.
- `.` finaliza o programa.

A implementação também permite a utilização de blocos delimitados por chaves (`{}`), preservando a compatibilidade com a estrutura anterior.

### Representação simplificada da sintaxe oficial

```text
<programa> -> KwProgram Identifier Colon <bloco> Dot EndOfFile

<bloco> -> KwBegin <lista_comandos> KwEnd
         | LeftBrace <lista_comandos> RightBrace

<lista_comandos> -> <comando> <lista_comandos>
                  | ε
```

A representação acima é um resumo estrutural da sintaxe reconhecida pela implementação, não uma substituição da gramática formal inicial nem uma nova tabela FIRST/FOLLOW.

Além disso, a implementação permite condições sem parênteses nas estruturas `if` e `while` e aceita o encerramento do último comando de um bloco sem ponto e vírgula, conforme os delimitadores de fechamento.

## 8. Relação entre a modelagem formal e a implementação

A modelagem formal apresentada nas seções anteriores representa a etapa inicial do desenvolvimento da gramática da MiniLang, baseada em blocos delimitados por chaves.

Posteriormente, a implementação do MiniComp foi adaptada para atender à sintaxe oficial da linguagem, incluindo o cabeçalho do programa, os delimitadores `begin` e `end` e o ponto final.

A implementação preservou a compatibilidade com a estrutura anterior, permitindo reconhecer os dois formatos de blocos.

Assim, os arquivos de modelagem formal documentam a gramática inicial, seus conjuntos FIRST e FOLLOW e sua tabela preditiva LL(1), enquanto o código-fonte contempla também as adaptações realizadas durante o desenvolvimento.

O parser utiliza descida recursiva para realizar a análise sintática. A tabela LL(1) não é consultada diretamente durante a execução do compilador.
