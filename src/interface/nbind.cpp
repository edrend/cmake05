#include "../core/Curve.h"
#include "../core/Point.h"
#include <nanobind/nanobind.h>
#include <nanobind/operators.h>
#include <nanobind/stl/string.h>
#include <type_traits>

int add(int a, int b) { return a + b; }

namespace nb = nanobind;

NB_MODULE(nbind, m) {
  m.def("add", &add);
  nb::class_<Point>(m, "Point")
      .def(nb::init<>())
      .def(nb::init<double, double>())
      .def("print", &Point::print)
      .def(nb::self == nb::self)
      .def("__hash__", [](const Point& p) { return std::hash<Point>{}(p); });
  //.def_rw("x", &Point::x);
  nb::class_<Curve>(m, "Curve")
      .def(nb::init<unsigned int>())
      .def(nb::self == nb::self)
      .def("__hash__", [](const Curve& c) { return std::hash<Curve>{}(c); })
      .def("__repr__", &Curve::to_string);
}
