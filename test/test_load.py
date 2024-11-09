import sys
import timeit

sys.path.insert(0, '.')
import binding

t = timeit.timeit(stmt="import binding;binding.add(1,5)", number=1000000)
print(f"Test took {t * 1000} ms")
