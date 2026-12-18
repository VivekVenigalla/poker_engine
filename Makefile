.PHONY: all debug release test run clean
all: debug

JOBS ?= 2

debug:
	cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug
	cmake --build build/debug -j$(JOBS)

release:
	cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
	cmake --build build/release -j$(JOBS)

test: debug
	ctest --test-dir build/debug --output-on-failure

run: release
	./build/release/main

clean:
	rm -rf build
