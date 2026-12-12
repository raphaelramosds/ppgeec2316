CXX=g++

CXXFLAGS=-O2 -g -Wall -Wextra --std=c++17

TARGETS= \
	LU_solver_main.out

%.out: %.cpp
	$(CXX) $< -o $@ $(CXXFLAGS)

all: $(TARGETS)

LU_solver_main.out: LU_solver_main.cpp matriz.cpp matriz.h read_input.h
	$(CXX) LU_solver_main.cpp matriz.cpp -o $@ $(CXXFLAGS)

run: LU_solver_main.out
	./LU_solver_main.out

clean:
	rm -f $(TARGETS)

.PHONY: all run clean
