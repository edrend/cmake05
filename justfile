build:
	cmake --preset linux-gcc-debug -S /home/edik/dev/cmake05lib -B /home/edik/dev/cmake05lib/build
	cmake --build /home/edik/dev/cmake05lib/build --target all -j 10
