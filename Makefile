CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2 -fPIC
LDFLAGS = -shared -ldl

all: sanitizer.so tests_bin

sanitizer.so: sanitizer.cpp sanitizer.h
	$(CXX) $(CXXFLAGS) sanitizer.cpp -o sanitizer.so $(LDFLAGS)

tests_bin: tests/tests.cpp sanitizer.cpp sanitizer.h
	$(CXX) -std=c++17 -Wall tests/tests.cpp sanitizer.cpp -o tests_bin -lpthread -ldl

test: tests_bin
	./tests_bin

clean:
	rm -f sanitizer.so tests_bin
	$(MAKE) -C tests/intests clean

.PHONY: all test clean