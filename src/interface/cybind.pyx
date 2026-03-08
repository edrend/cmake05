# cython: language_level=3
from libcpp.string cimport string
from libcpp.vector cimport vector

cdef extern from "../core/Point.h":
    cdef cppclass Point:
        Point() except +
        Point(double x, double y) except +
        double x() const
        double y() const
        void print()

cdef extern from "../core/Curve.h":
    cdef cppclass Curve:
        Curve(unsigned int size) except +
        string to_string()

def add(int a, int b):
    return a + b

cdef class CyPoint:
    cdef Point* _thisptr
    def __cinit__(self, double x=0, double y=0):
        self._thisptr = new Point(x, y)
    def __dealloc__(self):
        del self._thisptr
    def x(self):
        return self._thisptr.x()
    def y(self):
        return self._thisptr.y()
    def print(self):
        self._thisptr.print()
    def __repr__(self):
        return f"<example.Point '{self._thisptr.x()}'>"

cdef class CyCurve:
    cdef Curve* _thisptr
    def __cinit__(self, unsigned int size):
        self._thisptr = new Curve(size)
    def __dealloc__(self):
        del self._thisptr
    def __repr__(self):
        return self._thisptr.to_string().decode('utf-8')
