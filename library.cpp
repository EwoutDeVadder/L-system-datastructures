#include "library.h"

#include <iostream>
#include <stdexcept>

// Production Class
template<typename SymbolType>
Production<SymbolType>::Production(SymbolType predecessor, std::vector<SymbolType> successor){
    this->successor = successor;
    this->predecessor = predecessor;
}

template<typename SymbolType>
bool Production<SymbolType>::operator==(const Production& other) {
    return predecessor == other.predecessor && successor == other.successor;
}

// LSystemInterpreter Class

template<typename SymbolType>
LSystemInterpreter<SymbolType>::LSystemInterpreter(const std::vector<SymbolType> &axiom, // starting symbol
                                                   const std::unordered_set<Production<SymbolType>> &productions, // rules
                                                   const std::unordered_set<SymbolType> &alphabet) { // alphabet
    // check validity of productions
    std::unordered_set<SymbolType> list;
    for(auto rule : productions){
        if (!isValidProduction(rule, alphabet)) throw std::invalid_argument("Letter not in alphabet");
        if(!list.insert(rule.predecessor).second) throw std::invalid_argument("Rule predecessor already exists");
    }



}

template<typename SymbolType>
std::vector<SymbolType> LSystemInterpreter<SymbolType>::operator()() const {
    return std::vector<SymbolType>();
}

template<typename SymbolType>
void LSystemInterpreter<SymbolType>::reset() {

}

// Functions

template <typename SymbolType>
bool isValidProduction(const Production<SymbolType>& production, const std::unordered_set<SymbolType>& alphabet){
    if (!alphabet.count(production.predecessor)) return false;
    for (auto& s : production.successor) if (!alphabet.count(s)) return false;
    return true;
}