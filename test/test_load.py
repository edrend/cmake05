import sys
import timeit

sys.path.insert(0, '.')
import binding

t = timeit.timeit(stmt="import binding;binding.add(1,5)", number=1000000)
print(f"pybind took {t * 1000} ms")
t = timeit.timeit(stmt="import nbind;nbind.add(1,5)", number=1000000)
print(f"nanobind took {t * 1000} ms")
