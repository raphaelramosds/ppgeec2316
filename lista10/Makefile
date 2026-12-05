CXX=g++

CXXFLAGS=-O2 -g -Wall -Wextra --std=c++17

TARGETS= \
	tableau_main.out

%.out: %.cpp
	$(CXX) $< -o $@ $(CXXFLAGS)

all: $(TARGETS)

clean:
	rm -f $(TARGETS)

.PHONY: all run clean
