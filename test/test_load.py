import sys
import timeit
import time
import cProfile
from functools import wraps

sys.path.insert(0, '.')
import binding
import nbind
N=1000000

def perf(name):
    def decorator(function):
        @wraps(function)
        def wrapper(*args, **kwargs):
            start = time.perf_counter()
            for i in range(N):
                retval = function(*args, **kwargs)
            end = time.perf_counter()
            print(f"{name} took {1000 * (end - start)} ms")
            return retval
        return wrapper
    return decorator

@perf("pybind")
def pybind_test():
    binding.add(1,5)

@perf("nano")
def nanobind_test():
    nbind.add(1,5)
pybind_test()
nanobind_test()

#cProfile.run('binding.add(1,2)')
