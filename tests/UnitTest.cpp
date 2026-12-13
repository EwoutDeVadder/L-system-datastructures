
//
// Created by Ewout on 13/12/2026.
//
#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>

#include <vector>

#include "../library.h"


TEST_CASE("Production"){
    SECTION("Constructor [normal]"){
        Production<char> p('A', std::vector<char>{'A', 'B'});
        REQUIRE(p.predecessor == 'A');
        REQUIRE(p.successor == std::vector{'A', 'B'});
    }

    SECTION("Constructor [edge]"){
        Production<char> p('A', std::vector<char>{});
        REQUIRE(p.predecessor == 'A');
        REQUIRE(p.successor.empty());
    }

    SECTION("Equals [normal]"){
        Production<char> a('A', std::vector<char>{'A', 'B'});
        Production<char> b('A', std::vector<char>{'A', 'B'});

        REQUIRE(a == b);
    }

    SECTION("Equals [edge]"){
        Production<char> a('A', std::vector<char>{});
        Production<char> b('A', std::vector<char>{});

        REQUIRE(a == b);
    }

    SECTION("Equals [false]"){
        Production<char> a('A', std::vector<char>{'A', 'B'});
        Production<char> b('A', std::vector<char>{});

        REQUIRE(!(a == b));
    }
}

TEST_CASE("Hash"){
    std::hash<Production<char>> h;

    SECTION("Same productions [normal]"){
        REQUIRE(h(Production<char>('A', std::vector<char>{'A', 'B'})) ==
                h(Production<char>('A', std::vector<char>{'A', 'B'})));
    }

    SECTION("Char and Production [edge]"){
        REQUIRE(h(Production<char>('A', std::vector<char>{})) == std::hash<char>()('A'));
    }
}

TEST_CASE("Valid Production"){
    std::unordered_set<char> alphabet = {'A', 'B'};

    SECTION("Normal production + aplhabet [normal]"){
        Production<char> p('A', {'A', 'B'});

        REQUIRE(isValidProduction(p, alphabet));
    }

    SECTION("Empty sucessor + alphabet [edge]"){
        Production<char> p('A', std::vector<char>{});

        REQUIRE(isValidProduction(p, alphabet));
    }
}

TEST_CASE("LSystem Interpreter"){
    std::unordered_set<char> alphabet = {'A', 'B'};
    std::unordered_set<Production<char>> rules{Production<char>('A', std::vector<char>{'A', 'B'}), Production<char>('B', 'A')};
    LSystemInterpreter<char> lsys(std::vector<char>{'A'}, rules, alphabet);

    // constructor

    SECTION("Normal Behaviour [normal]") {
        REQUIRE_NOTHROW(LSystemInterpreter<char>(std::vector<char>{'A'}, rules, alphabet));
        REQUIRE(lsys() == std::vector<char>{'A', 'B'});
    }

    SECTION("Axiom not in alphabet [edge]") {
        std::unordered_set<Production<char>> rules;
        REQUIRE_THROWS_AS(LSystemInterpreter<char>(std::vector<char>{'X'}, rules, alphabet), std::invalid_argument);
    }

    // reset

    SECTION("Axiom after reset [normal]") {
        lsys();
        lsys();
        lsys.reset();
        REQUIRE(lsys() == std::vector<char>{'A', 'B'});
    }

    SECTION("Reset without iterations [edge]") {
        lsys.reset();
        REQUIRE(lsys() == std::vector<char>{'A', 'B'});
    }

    // iterate

    SECTION("Algea [normal]") {
        REQUIRE(lsys() == std::vector<char>{'A', 'B'});
        REQUIRE(lsys() == std::vector<char>{'A', 'B', 'A'});
        REQUIRE(lsys() == std::vector<char>{'A', 'B', 'A', 'A', 'B'});
    }

    SECTION("Emptry axiom [edge]") {
        std::unordered_set<Production<char>> rules{Production<char>('A', std::vector<char>{'A', 'A'})};
        LSystemInterpreter<char> lsys(std::vector<char>{}, rules, alphabet);

        REQUIRE(lsys().empty());
        REQUIRE(lsys().empty());
    }
}
