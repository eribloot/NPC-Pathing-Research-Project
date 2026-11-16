CXX = g++
CXXFLAGS = -std=c++17 -02 -Wall -Wextra -pthread
TARGET = pathfinder
SRC = src/main.cpp

all: $(TARGET)

$(TARGET): $(SRC) src/common/maze.hpp src/common/metrics.hpp src/bfs/bfs.hpp
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)


rm -f $(TARGET) *.o