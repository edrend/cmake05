import sys
import timeit
import time
from functools import wraps

sys.path.insert(0, '.')
import binding
import nbind
try:
    import cybind
except ImportError:
    print("Warning: Cython module not found. Make sure to build it first.")
    cybind = None

# Pure Python implementations for comparison
def py_add(a, b):
    return a + b

class PyPoint:
    def __init__(self, x=0, y=0):
        self._x = x
        self._y = y
    
    def x(self):
        return self._x
    
    def y(self):
        return self._y
    
    def print(self):
        print(f"Point ({self._x}, {self._y})")
    
    def __eq__(self, other):
        if not isinstance(other, PyPoint): return False
        return self._x == other._x and self._y == other._y

    def __hash__(self):
        return hash((self._x, self._y))

    def __repr__(self):
        return f"<example.Point '{self._x}'>"

class PyCurve:
    def __init__(self, size):
        self.values = [0.0] * size
    
    def __eq__(self, other):
        if not isinstance(other, PyCurve): return False
        return self.values == other.values

    def __hash__(self):
        return hash(tuple(self.values))

    def __repr__(self):
        return f"<pricing.Curve size '{len(self.values)}'>"

# --- Functional Verification ---
print("\nFunctional Verification:")
print("-" * 55)

def verify_bindings(name, mod, point_class, curve_class):
    p1 = point_class(1.0, 2.0)
    p2 = point_class(1.0, 2.0)
    p3 = point_class(3.0, 4.0)
    
    print(f"{name:10} | Point eq: {p1 == p2} (expected True), {p1 == p3} (expected False)")
    print(f"{name:10} | Point hash: {hash(p1) == hash(p2)} (expected True)")
    
    c1 = curve_class(10)
    c2 = curve_class(10)
    c3 = curve_class(5)
    print(f"{name:10} | Curve eq: {c1 == c2} (expected True), {c1 == c3} (expected False)")

verify_bindings("pybind11", binding, binding.Point, binding.Curve)
verify_bindings("nanobind", nbind, nbind.Point, nbind.Curve)
if cybind:
    verify_bindings("cython", cybind, cybind.CyPoint, cybind.CyCurve)
verify_bindings("python", None, PyPoint, PyCurve)
print("-" * 55)

def perf(name, N=1000000):
    def decorator(function):
        @wraps(function)
        def wrapper(*args, **kwargs):
            start = time.perf_counter()
            for _ in range(N):
                function(*args, **kwargs)
            end = time.perf_counter()
            print(f"{name:15} | {N:8} iterations | {(1000 * (end - start)):8.2f} ms")
        return wrapper
    return decorator

print(f"{'Test':15} | {'Iterations':8} | {'Time (ms)':10}")
print("-" * 55)

# --- Add Function ---
@perf("pybind add")
def test_pybind_add():
    binding.add(1, 5)

@perf("nanobind add")
def test_nano_add():
    nbind.add(1, 5)

@perf("python add")
def test_python_add():
    py_add(1, 5)

@perf("cython add")
def test_cython_add():
    if cybind: cybind.add(1, 5)

test_pybind_add()
test_nano_add()
test_python_add()
test_cython_add()
print("-" * 55)

# --- Point Construction ---
@perf("pybind point")
def test_pybind_point():
    binding.Point(1.0, 2.0)

@perf("nanobind point")
def test_nano_point():
    nbind.Point(1.0, 2.0)

@perf("python point")
def test_python_point():
    PyPoint(1.0, 2.0)

@perf("cython point")
def test_cython_point():
    if cybind: cybind.CyPoint(1.0, 2.0)

test_pybind_point()
test_nano_point()
test_python_point()
test_cython_point()
print("-" * 55)

# --- Curve Construction ---
N_CURVE = 100000
@perf("pybind curve", N=N_CURVE)
def test_pybind_curve():
    binding.Curve(100)

@perf("nanobind curve", N=N_CURVE)
def test_nano_curve():
    nbind.Curve(100)

@perf("python curve", N=N_CURVE)
def test_python_curve():
    PyCurve(100)

@perf("cython curve", N=N_CURVE)
def test_cython_curve():
    if cybind: cybind.CyCurve(100)

test_pybind_curve()
test_nano_curve()
test_python_curve()
test_cython_curve()
print("-" * 55)
