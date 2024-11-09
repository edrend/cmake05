alias b:=build

build:
	cmake --preset linux-gcc-release -S /home/edik/dev/cmake05lib -B /home/edik/dev/cmake05lib/build
	cmake --build /home/edik/dev/cmake05lib/build --target all -j 10

test: build
  python test/test_load.py 
