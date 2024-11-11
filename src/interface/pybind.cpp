#include <iostream>
#include <pybind11/pybind11.h>
#include <pybind11/stl_bind.h>
#include "../core/Point.h"
#include "pybind.h"

namespace py = pybind11;

int add(int i, int j) {
    return i + j;
}

int greet(std::string name) {
    std::cout << name << std::endl;
    return 0;
}
// py::scoped_interpreter guard{}; // start the interpreter and keep it alive
// py::print("Hello, World!"); // use the Python API
PYBIND11_MODULE(binding, m) {
    m.doc() = "pybind11 example plugin"; // optional module docstring

    // py::bind_vector<std::vector<int>>(m, "VectorInt");
    // py::bind_vector<std::vector<float>>(m, "VectorFloat");

    m.def("add", &add, "A function that adds two numbers");
    m.def("greet", &greet, "A function that greets");
    py::class_<Point>(m, "Point")
        .def(py::init<>())
        .def(py::init<double, double>())
        .def("print", &Point::print)
        .def("__repr__",
        [](const Point &a) {
             return "<example.Point '" + std::to_string(a.x()) + "'>";
        });
  
    /*
    m.def("newMessage", &data::serialization::newMessage, "Create new FB message");
    m.def("readMessage", &data::serialization::readMessage, "Read FB message from file");

    py::class_<Curve>(m, "Curve")
            .def(py::init<>())
            .def("add", &Curve::add)
            .def_property_readonly("terms", &Curve::getTerms)
            .def("__repr__",&Curve::to_string);
    */


}
