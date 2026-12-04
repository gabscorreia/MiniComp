#include "symbol_table.h"

#include <cassert>
#include <iostream>

int main() {
    SymbolTable symbols;

    // Verifica variável inexistente.
    assert(!symbols.exists("x"));

    // Armazena e consulta um valor.
    symbols.set("x", 10);
    assert(symbols.exists("x"));
    assert(symbols.get("x") == 10);

    // Atualiza o valor da variável.
    symbols.set("x", 25);
    assert(symbols.get("x") == 25);

   // Verifica se variável inexistente recebe zero.
    assert(!symbols.exists("y"));
    assert(symbols.get("y") == 0);
    assert(symbols.exists("y"));

    std::cout << "Todos os testes da tabela de simbolos passaram.\n";

    return 0;
}
