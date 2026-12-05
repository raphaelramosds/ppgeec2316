CXX=g++

CXXFLAGS=-O2 -g -Wall -Wextra --std=c++17

TARGETS= \
	tableau_main.out

%.out: %.cpp
	$(CXX) $< -o $@ $(CXXFLAGS)

all: $(TARGETS)

tableau_main.out: tableau_main.cpp tableau.cpp tableau.hpp
	$(CXX) tableau_main.cpp tableau.cpp -o $@ $(CXXFLAGS)

clean:
	rm -f $(TARGETS)

.PHONY: all run clean
