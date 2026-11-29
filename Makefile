CXX = g++

CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pthread

TARGET = pathfinder

SRCS = src/main.cpp \
       src/common/maze.cpp \
       src/bfs/bfs.cpp \
       src/genetic/genetic.cpp \
       src/brute/brute.cpp \

HEADERS = src/common/maze.hpp \
          src/common/metrics.hpp \
          src/bfs/bfs.hpp \
          src/genetic/genetic.hpp

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o