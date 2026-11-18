CXX = g++
CXXFLAGS = -std=c++17 -02 -Wall -Wextra -pthread
TARGET = pathfinder
SRCS = src/main.cpp src/common/maze.cpp
HEADERS = src/common/maze.hpp

all: $(TARGET)

$(TARGET): $(SRCS) ${HEADERS}
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)


rm -f $(TARGET) ${TARGET}.exe *.o