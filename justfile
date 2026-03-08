alias b:=build
PRESET:="linux-gcc-release"

build:
	cmake --preset {{PRESET}} -S /home/edik/dev/cmake05lib -B /home/edik/dev/cmake05lib/build
	cmake --build /home/edik/dev/cmake05lib/build -j 10

test: build
  PYTHONPATH=build/src/interface python test/test_load.py 

clean:
  rm -rf build
