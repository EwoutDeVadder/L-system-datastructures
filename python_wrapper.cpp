//
// Created by Ewout on 29/11/2026.
//
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "library.h"

#include <string>

namespace py = pybind11;
using Prod = Production<char>;
using LSys = LSystemInterpreter<char>;

// Python strings <-> std::vector<char>
static std::vector<char> toVec(const std::string& s) { return {s.begin(), s.end()}; }
static std::string toStr(const std::vector<char>& v) { return {v.begin(), v.end()}; }

PYBIND11_MODULE(lsystem_cpp, m) {
    m.doc() = "L-system library (C++ classes via pybind11)";

    // PRODUCTION

    py::class_<Prod>(m, "Production")
    .def(py::init([](char predecessor, const std::string& successor) {
        return Prod(predecessor, toVec(successor));
    }), py::arg("predecessor"), py::arg("successor"))

    .def_readonly("predecessor", &Prod::predecessor)
    .def_property_readonly("successor",[](const Prod& p) { return toStr(p.successor); })

    .def("__eq__", &Prod::operator==)

    // needed so Productions can be put in a Python set
    .def("__hash__", [](const Prod& p) { return std::hash<Prod>()(p); })

    // optional for printing
    .def("__repr__", [](const Prod& p) {
        return "Production('" + std::string(1, p.predecessor) + "' -> '" +
        toStr(p.successor) + "')";
    });

    // IS VALID PRODUCTION

    m.def("is_valid_production",[](const Prod& p, const std::string& alphabet) {
        std::unordered_set<char> a(alphabet.begin(), alphabet.end());
        return isValidProduction(p, a);
    },
    py::arg("production"), py::arg("alphabet"));

    // Lsystem

    py::class_<LSys>(m, "LSystemInterpreter")
    .def(py::init([](const std::string& axiom,
                     const std::unordered_set<Prod>& productions,
                     const std::string& alphabet) {
        return new LSys(toVec(axiom), productions, std::unordered_set<char>(alphabet.begin(), alphabet.end()));
    }), py::arg("axiom"), py::arg("productions"), py::arg("alphabet"))
    .def("reset", &LSys::reset)
    .def("__call__", [](const LSys& s) { return toStr(s()); });
}