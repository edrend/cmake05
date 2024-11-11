import sys
import timeit
import time
import cProfile

sys.path.insert(0, '.')
import binding
import nbind
N=1000000

def perf(func):
    def inner1(*args, **kwargs):
        start = time.perf_counter()
        for i in range(N):
            func(*args, **kwargs)
        end = time.perf_counter()
        print(f"took {1000 * (end - start)} ms")
    return inner1

@perf
def pybind_test():
    binding.add(1,5)

@perf
def nanobind_test():
    nbind.add(1,5)
pybind_test()
nanobind_test()

#cProfile.run('binding.add(1,2)')
