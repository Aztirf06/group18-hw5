

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

all: hw5

hw5: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o hw5

run: hw5
	./hw5

clean:
	rm -f hw5


