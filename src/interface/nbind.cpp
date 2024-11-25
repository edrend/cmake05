#include <nanobind/nanobind.h>
#include <nanobind/stl/string.h>
#include "../core/Point.h"
#include "../core/Curve.h"

int add(int a, int b) { return a + b; }

namespace nb = nanobind;

NB_MODULE(nbind, m) {
    m.def("add", &add);
    nb::class_<Point>(m, "Point")
        .def(nb::init<>())
        .def(nb::init<double, double>())
        .def("print", &Point::print);
        //.def_rw("x", &Point::x);
    nb::class_<Curve>(m, "Curve")
            .def(nb::init<unsigned int>())
            .def("__repr__",&Curve::to_string);
 }
