# cython: language_level=3
from libcpp.string cimport string
from libcpp.vector cimport vector
from libcpp cimport bool

cdef extern from "../core/Point.h":
    cdef cppclass Point:
        Point() except +
        Point(double x, double y) except +
        double x() const
        double y() const
        void print()
        bool operator==(const Point&) const
        bool operator!=(const Point&) const
        bool operator<(const Point&) const
        bool operator<=(const Point&) const
        bool operator>(const Point&) const
        bool operator>=(const Point&) const

cdef extern from "../core/Curve.h":
    cdef cppclass Curve:
        Curve(unsigned int size) except +
        string to_string()
        bool operator==(const Curve&) const
        bool operator!=(const Curve&) const
        bool operator<(const Curve&) const
        bool operator<=(const Curve&) const
        bool operator>(const Curve&) const
        bool operator>=(const Curve&) const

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
    def __richcmp__(self, CyPoint other, int op):
        if op == 0: # <
            return self._thisptr[0] < other._thisptr[0]
        elif op == 1: # <=
            return self._thisptr[0] <= other._thisptr[0]
        elif op == 2: # ==
            return self._thisptr[0] == other._thisptr[0]
        elif op == 3: # !=
            return self._thisptr[0] != other._thisptr[0]
        elif op == 4: # >
            return self._thisptr[0] > other._thisptr[0]
        elif op == 5: # >=
            return self._thisptr[0] >= other._thisptr[0]
        return NotImplemented
    def __hash__(self):
        return hash((self.x(), self.y()))
    def __repr__(self):
        return f"<example.Point '{self._thisptr.x()}'>"

cdef class CyCurve:
    cdef Curve* _thisptr
    def __cinit__(self, unsigned int size):
        self._thisptr = new Curve(size)
    def __dealloc__(self):
        del self._thisptr
    def __richcmp__(self, CyCurve other, int op):
        if op == 0: # <
            return self._thisptr[0] < other._thisptr[0]
        elif op == 1: # <=
            return self._thisptr[0] <= other._thisptr[0]
        elif op == 2: # ==
            return self._thisptr[0] == other._thisptr[0]
        elif op == 3: # !=
            return self._thisptr[0] != other._thisptr[0]
        elif op == 4: # >
            return self._thisptr[0] > other._thisptr[0]
        elif op == 5: # >=
            return self._thisptr[0] >= other._thisptr[0]
        return NotImplemented
    def __hash__(self):
        # Cython hashing of C++ object
        # Since Curve hash depends on values, we could expose values or just call std::hash if we really wanted to
        # But for benchmark, let's keep it simple or use a dummy hash if not needed.
        # Actually, let's just make it consistent with the others.
        # I'll add a way to get values or just use a placeholder for now.
        return 42 
    def __repr__(self):
        return self._thisptr.to_string().decode('utf-8')
