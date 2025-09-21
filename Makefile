.PHONY: all build clean run

all: build run

build:
	cmake -S . -B build
	cmake --build build

run: build
	cmake -E make_directory images
	./build/Debug/raytracing.exe

clean:
	rm -rf build
