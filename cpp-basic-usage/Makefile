SOURCES := $(wildcard src/*.cpp)
BINS := $(patsubst src/%.cpp,bin/%,$(SOURCES))

CXX := g++-15
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra

.PHONY: all clean

all: $(BINS)

bin/%: src/%.cpp | bin
	$(CXX) $(CXXFLAGS) -o $@ $<

bin:
	mkdir -p bin

clean:
	rm -rf bin/*
