from setuptools import setup, Extension
from Cython.Build import cythonize
import os

ext = Extension(
    "cybind",
    sources=["src/interface/cybind.pyx", "src/core/Point.cpp", "src/core/Curve.cpp"],
    include_dirs=["src/core"],
    language="c++",
    extra_compile_args=["-std=c++20", "-O3", "-DNDEBUG"],
)

setup(
    name="cybind",
    ext_modules=cythonize(ext),
)
