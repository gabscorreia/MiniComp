# Especificação da Linguagem MiniLang

## 1. Características gerais

A MiniLang é uma linguagem imperativa desenvolvida para fins acadêmicos, utilizada no projeto MiniComp para demonstrar as etapas de análise léxica, análise sintática e execução de programas.

Suas principais características são:

- Manipulação de números inteiros.
- Utilização de variáveis em escopo global.
- Atribuição de valores.
- Comandos de entrada e saída.
- Estruturas condicionais (`if`, `then` e `else`).
- Estruturas de repetição (`while` e `do`).
- Expressões aritméticas e relacionais.
- Comentários de linha e de bloco.
- Compatibilidade com a sintaxe oficial baseada em `program`, `begin` e `end`, além da estrutura anterior com chaves (`{}`).

## 2. Palavras reservadas

As palavras reservadas da linguagem são:

| Palavra | Descrição |
|---|---|
| `program` | Inicia a declaração de um programa. |
| `begin` | Inicia um bloco de comandos. |
| `end` | Finaliza um bloco de comandos. |
| `read` | Realiza a leitura de um valor. |
| `write` | Exibe um valor na saída. |
| `if` | Inicia uma estrutura condicional. |
| `then` | Indica o bloco executado quando a condição é verdadeira. |
| `else` | Indica o bloco alternativo de uma condição. |
| `while` | Inicia uma estrutura de repetição. |
| `do` | Indica o bloco executado durante a repetição. |
| `int` | Palavra reservada para uso futuro. |

As palavras reservadas são reconhecidas pelo analisador léxico e não podem ser utilizadas como identificadores. A linguagem diferencia letras maiúsculas de minúsculas.

## 3. Tokens

### 3.1 Identificadores

Os identificadores representam os nomes das variáveis.

- Devem começar com uma letra ou sublinhado (`_`).
- Podem conter letras, números e sublinhados.
- Não podem utilizar palavras reservadas.

Exemplos:

```text
a
contador
soma_ate_zero
valor1
_variavel
```

### 3.2 Números inteiros

Os números inteiros são formados por uma ou mais casas decimais:

```text
0
10
250
1000
```

### 3.3 Operadores

A linguagem reconhece os seguintes operadores:

**Aritméticos:**

| Operador | Operação |
|---|---|
| `+` | Adição |
| `-` | Subtração |
| `*` | Multiplicação |
| `/` | Divisão |
| `%` | Resto da divisão |

**Relacionais:**

| Operador | Operação |
|---|---|
| `==` | Igualdade |
| `!=` | Diferença |
| `<` | Menor que |
| `>` | Maior que |
| `<=` | Menor ou igual |
| `>=` | Maior ou igual |

Os operadores `!=`, `<=` e `>=`, assim como `%`, são recursos adicionais reconhecidos pela implementação.

### 3.4 Símbolos e delimitadores

| Símbolo | Finalidade |
|---|---|
| `=` | Atribuição |
| `(` e `)` | Delimitação de expressões e argumentos |
| `{` e `}` | Delimitação de blocos na sintaxe anterior |
| `;` | Separação de comandos |
| `:` | Separação entre o identificador do programa e seu bloco |
| `.` | Encerramento do programa |

### 3.5 Comentários

A linguagem permite dois tipos de comentários:

- Comentários de linha, iniciados por `//`, que se estendem até o final da linha.
- Comentários de bloco, delimitados por `/*` e `*/`, que podem ocupar várias linhas.

Os comentários são ignorados pelo analisador léxico. Comentários de bloco não finalizados geram erro léxico.

## 4. Sintaxe oficial

A estrutura oficial de um programa MiniLang é composta por uma declaração de programa, seguida de um bloco de comandos e finalizada por ponto.

Estrutura geral:

```text
program identificador:
begin
    comandos
end.
```

Exemplo:

```text
program exemplo:
begin
    a = 10;
    b = 20;
    write(a + b)
end.
```

O cabeçalho identifica o programa. Os comandos ficam delimitados pelas palavras reservadas `begin` e `end`.

O ponto final indica o encerramento do programa.

## 5. Comandos da linguagem

### 5.1 Atribuição

Permite atribuir o resultado de uma expressão a uma variável.

```text
a = 10;
b = a + 5;
```

### 5.2 Entrada de dados

O comando `read` permite receber um valor e armazená-lo em uma variável.

```text
read(a);
```

### 5.3 Saída de dados

O comando `write` permite exibir o resultado de uma expressão.

```text
write(a);
write(a + 10);
```

### 5.4 Estrutura condicional

A estrutura `if` permite executar comandos conforme o resultado de uma condição. O bloco `else` é opcional.

```text
if a < 10 then
begin
    write(a)
end
else
begin
    write(0)
end;
```

### 5.5 Estrutura de repetição

A estrutura `while` executa um bloco de comandos enquanto a condição especificada for verdadeira.

```text
while a < 10 do
begin
    a = a + 1
end;
```

## 6. Expressões e precedência de operadores

As expressões podem combinar números, variáveis e operadores aritméticos.

A precedência dos operadores segue a seguinte ordem:

1. Parênteses.
2. Multiplicação, divisão e módulo.
3. Adição e subtração.
4. Operadores relacionais.

Operadores de mesma precedência são avaliados conforme as regras implementadas pelo analisador sintático.

Exemplo:

```text
resultado = (a + b) * 2;
```

As expressões relacionais são utilizadas nas condições das estruturas `if` e `while`.

## 7. Regras e restrições

- A linguagem diferencia letras maiúsculas de minúsculas.
- As variáveis possuem escopo global.
- Variáveis não inicializadas possuem valor padrão igual a zero.
- Os comandos são separados por ponto e vírgula (`;`).
- O último comando de um bloco pode ser seguido diretamente pelo delimitador de fechamento.
- Comentários de linha (`//`) e de bloco (`/* ... */`) são ignorados pelo analisador léxico.
- Comentários de bloco não finalizados geram erro léxico.
- A divisão e o módulo por zero geram erro durante a execução.
- A entrada de valores negativos não é permitida pela implementação.

## 8. Compatibilidade com a sintaxe anterior

Além da sintaxe oficial, o compilador mantém compatibilidade com a estrutura anterior de blocos delimitados por chaves (`{}`).

Exemplo:

```text
{
    a = 10;
    write(a);
}
```

Essa compatibilidade permite reconhecer programas escritos no formato utilizado nas etapas iniciais do desenvolvimento do projeto.

## 9. Limitações da linguagem

A MiniLang possui um conjunto reduzido de recursos, adequado aos objetivos acadêmicos do projeto.

Entre suas limitações estão:

- Não possui declaração explícita de variáveis.
- Não possui funções ou procedimentos.
- Não possui estruturas de dados como vetores ou matrizes.
- Não possui definição de tipos além da manipulação de números inteiros.

Essas limitações mantêm a linguagem simples e permitem concentrar o desenvolvimento nas etapas fundamentais de um compilador, como análise léxica, análise sintática e interpretação.
