#include "library.h"

#include <iostream>
#include <stdexcept>

// Production Class
template<typename SymbolType>
Production<SymbolType>::Production(SymbolType predecessor, std::vector<SymbolType> successor) : predecessor(predecessor), successor(successor) {}

template<typename SymbolType>
Production<SymbolType>::Production(SymbolType predecessor, SymbolType successor) : predecessor(predecessor), successor{successor} {}

template<typename SymbolType>
bool Production<SymbolType>::operator==(const Production& other) const{
    return predecessor == other.predecessor && successor == other.successor;
}

// LSystemInterpreter Class

template<typename SymbolType>
LSystemInterpreter<SymbolType>::LSystemInterpreter(const std::vector<SymbolType> &axiom, // starting symbol
                                                   const std::unordered_set<Production<SymbolType>> &productions, // rules
                                                   const std::unordered_set<SymbolType> &alphabet) // alphabet
                                                   : axiom(axiom), currentIteration(axiom)/*, productions(productions)*/{
    // check validity of axiom
    for (const auto& s : axiom){
        if (alphabet.find(s) == alphabet.end()) throw std::invalid_argument("Axiom contains a symbol not in the alphabet"); // element == null basically
    }

    // check validity of productions
    std::unordered_set<SymbolType> predecessorsPresent;
    for (auto& rule: productions) {
        if (!isValidProduction(rule, alphabet)) throw std::invalid_argument("Letter not in alphabet");
        if (!predecessorsPresent.insert(rule.predecessor).second) throw std::invalid_argument("Rule predecessor already exists");

        productionLUT.insert({rule.predecessor, rule.successor});
    }

    std::unordered_set<SymbolType> notPresent;
    for (const auto& needed : alphabet)
        if (predecessorsPresent.find(needed) == predecessorsPresent.end()) notPresent.insert(needed);

    for(const auto& needed : notPresent){
        //this->productions.insert(Production<SymbolType>(needed, needed));
        productionLUT.insert({needed, {needed}});
    }
}

template<typename SymbolType>
void LSystemInterpreter<SymbolType>::reset() {
    currentIteration = axiom;
}

template<typename SymbolType>                                                   // OT( n + m )  n = current iteration  m = next iteration
std::vector<SymbolType> LSystemInterpreter<SymbolType>::operator()() const {    // OS( 2m ) -> returns a copy
    std::vector<SymbolType> newIteration;
    newIteration.reserve(currentIteration.size() * 2); // cheap memory cost estimate

    for (const auto& predecessor : currentIteration){
        auto successors = productionLUT.find(predecessor); // O(1) on average
        newIteration.insert(newIteration.end(), successors->second.begin(), successors->second.end());
    }

    currentIteration = std::move(newIteration);
    return currentIteration;
}

// Functions

template <typename SymbolType>
bool isValidProduction(const Production<SymbolType>& production, const std::unordered_set<SymbolType>& alphabet){
    if (!alphabet.count(production.predecessor)) return false;
    for (auto& s : production.successor) if (!alphabet.count(s)) return false;
    return true;
}