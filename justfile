alias b:=build
PRESET:="linux-gcc-release"

build:
	cmake --preset {{PRESET}} -S /home/edik/dev/cmake05lib -B /home/edik/dev/cmake05lib/build -DVCPKG_CMAKE_CONFIGURE_OPTIONS="-DCMAKE_POLICY_VERSION_MINIMUM=3.5"
	cmake --build /home/edik/dev/cmake05lib/build -j 10
	PYTHON_EXE=$(find build/vcpkg_installed -name python3 -type f -executable | head -n 1); \
	$PYTHON_EXE src/interface/setup_cython.py build_ext --inplace

test: build
  PYTHON_EXE=$(find build/vcpkg_installed -name python3 -type f -executable | head -n 1); \
  PYTHONPATH=build/src/interface:. $PYTHON_EXE test/test_load.py

clean:
  rm -rf build
