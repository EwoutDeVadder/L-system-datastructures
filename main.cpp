//
// Created by Ewout on 29/11/2026.
//
#include "library.cpp"   // templates are defined in the .cpp, so include it

#include <iostream>
#include <string>

int main() {
    std::unordered_set<Production<char>> productions = {
            Production<char>('A', std::vector<char>{'B', 'C'}),
            Production<char>('B', std::vector<char>{'A', '['}),
            Production<char>('C', std::vector<char>{'D','A', 'B'}),
            Production<char>('D', std::vector<char>{'D', 'C'}),
            Production<char>('[', std::vector<char>{'[', 'C', ']'}),
            Production<char>(']', std::vector<char>{'A', ']'})
    };
    std::unordered_set<char> alphabet = {'A', 'B', 'C', 'D', '[', ']'};

    LSystemInterpreter<char> lsystem({'A'}, productions, alphabet);

    for (int i = 1; i <= 5; ++i) {
        auto result = lsystem();
        std::cout << i << ": " << std::string(result.begin(), result.end()) << "\n";
    }
}