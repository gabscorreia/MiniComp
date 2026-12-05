#include "symbol_table.h"

void SymbolTable::set(const std::string& name, int value) {
    symbols_[name] = value;
}

int SymbolTable::get(const std::string& name) {
    return symbols_[name];
}

bool SymbolTable::exists(const std::string& name) const {
    return symbols_.find(name) != symbols_.end();
}
