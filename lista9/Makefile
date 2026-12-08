CXX=g++

CXXFLAGS=-O2 -g -Wall -Wextra --std=c++17

TARGETS= \
	dft_main.out \
	fft_main.out \
	fft_dft_compare_main.out \
	conv_main.out

%.out: %.cpp
	$(CXX) $< -o $@ $(CXXFLAGS)

all: $(TARGETS)

dft_main.out: dft_main.cpp dft.cpp dft.hpp
	$(CXX) dft_main.cpp dft.cpp -o $@ $(CXXFLAGS)

fft_main.out: fft_main.cpp fft.cpp fft.hpp dft.cpp dft.hpp
	$(CXX) fft_main.cpp fft.cpp dft.cpp -o $@ $(CXXFLAGS)

fft_dft_compare_main.out: fft_dft_compare_main.cpp fft.cpp fft.hpp dft.cpp dft.hpp
	$(CXX) fft_dft_compare_main.cpp fft.cpp dft.cpp -o $@ $(CXXFLAGS)

conv_main.out: conv_main.cpp conv.cpp conv.hpp fft.cpp fft.hpp
	$(CXX) conv_main.cpp conv.cpp fft.cpp -o $@ $(CXXFLAGS)

clean:
	rm -f $(TARGETS)

.PHONY: all run clean
