import sys
import timeit
import time
import cProfile
from functools import wraps

sys.path.insert(0, '.')
import binding
# import nbind

def perf(name):
    N=1000000
    def decorator(function):
        @wraps(function)
        def wrapper(*args, **kwargs):
            start = time.perf_counter()
            for i in range(N):
                retval = function(*args, **kwargs)
            end = time.perf_counter()
            print(f"{name} took {(1000 * (end - start)):.2f} ms")
            return retval
        return wrapper
    return decorator


@perf("pybind")
def pybind_test():
    binding.add(1, 5)


# @perf("nano")
# def nanobind_test():
#     nbind.add(1, 5)


@perf("pybind point")
def pybind_mem():
    binding.Point(1, 2)


@perf("pybind curve")
def pybind_curve():
    binding.Curve(100)


@perf("nano curve")
def nano_curve():
    binding.Curve(100)

# @perf("nanobind mem")
# def nano_mem():
#     nbind.Point(1,2)

pybind_test()
# nanobind_test()
pybind_mem()
# nano_mem()
pybind_curve()
nano_curve()

ps = []
for i in range(100000):
    ps.append(binding.Point(i,i))
# input("Press any key")
#cProfile.run('binding.add(1,2)')
