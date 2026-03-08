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

@perf("cython add")
def test_cython_add():
    if cybind: cybind.add(1, 5)

test_pybind_add()
test_nano_add()
test_cython_add()
print("-" * 55)

# --- Point Construction ---
@perf("pybind point")
def test_pybind_point():
    binding.Point(1.0, 2.0)

@perf("nanobind point")
def test_nano_point():
    nbind.Point(1.0, 2.0)
@perf("cython point")
def test_cython_point():
    if cybind: cybind.CyPoint(1.0, 2.0)

test_pybind_point()
test_nano_point()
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


@perf("cython curve", N=N_CURVE)
def test_cython_curve():
    if cybind: cybind.CyCurve(100)

test_pybind_curve()
test_nano_curve()
test_cython_curve()
print("-" * 55)
