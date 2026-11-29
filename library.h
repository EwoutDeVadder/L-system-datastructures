#ifndef L_SYSTEMS_LIBRARY_H
#define L_SYSTEMS_LIBRARY_H

#include <vector>
#include <unordered_set>
#include <unordered_map>


template <typename SymbolType>
class Production
{
public:
     const SymbolType predecessor;
     const std::vector<SymbolType> successor;
     Production(SymbolType predecessor, std::vector<SymbolType> successor);
     Production(SymbolType predecessor, SymbolType successor);
     bool operator==(const Production& other) const;
};

// std::unordered_set needs a hash for Production.
// Polynomial hash
template <typename SymbolType>
struct std::hash<Production<SymbolType>> {
    size_t operator()(const Production<SymbolType> &p) const {
        size_t h = hash<SymbolType>()(p.predecessor);
        for (const auto &s: p.successor)
            h = h * 31 + hash<SymbolType>()(s);
        return h;
    }
};


template <typename SymbolType>
bool isValidProduction(
     const Production<SymbolType>& production,
     const std::unordered_set<SymbolType>& alphabet
);

template <typename SymbolType>
class LSystemInterpreter
{
private:
    std::vector<SymbolType> axiom;
    mutable std::vector<SymbolType> currentIteration;
    //std::unordered_set<Production<SymbolType>> productions;
    std::unordered_map<SymbolType, std::vector<SymbolType>> productionLUT;

 public:
     LSystemInterpreter(
     const std::vector<SymbolType>& axiom,
     const std::unordered_set<Production<SymbolType>>& productions,
     const std::unordered_set<SymbolType>& alphabet
     );

     void reset();
     std::vector<SymbolType> operator() () const;
};


#include "library.tpp"
#endif //L_SYSTEMS_LIBRARY_H
