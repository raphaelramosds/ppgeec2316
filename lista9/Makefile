CXX=g++

CXXFLAGS=-O2 -g -Wall -Wextra --std=c++17

TARGETS= \
	LU_solver_main.out \
	inv_main.out \
	LUP_main.out

%.out: %.cpp
	$(CXX) $< -o $@ $(CXXFLAGS)

all: $(TARGETS)

LU_solver_main.out: LU_solver_main.cpp lu.cpp lu.h matriz.cpp matriz.h read_input.h
	$(CXX) LU_solver_main.cpp lu.cpp matriz.cpp -o $@ $(CXXFLAGS)

inv_main.out: inv_main.cpp lup.cpp lup.h lu.cpp lu.h matriz.cpp matriz.h read_input.h
	$(CXX) inv_main.cpp lup.cpp lu.cpp matriz.cpp -o $@ $(CXXFLAGS)

LUP_main.out: LUP_main.cpp lup.cpp lup.h lu.cpp lu.h matriz.cpp matriz.h read_input.h
	$(CXX) LUP_main.cpp lup.cpp lu.cpp matriz.cpp -o $@ $(CXXFLAGS)

run: LU_solver_main.out
	./LU_solver_main.out

clean:
	rm -f $(TARGETS)

.PHONY: all run clean
