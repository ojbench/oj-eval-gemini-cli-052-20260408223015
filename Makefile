CXX = g++
CXXFLAGS = -O3 -std=c++14

all: code

code: code.cpp
	$(CXX) $(CXXFLAGS) code.cpp -o code

clean:
	rm -f code
