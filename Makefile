# Compiler
CXX = g++

# Compiler flags
# -std=c++11 -- the C++11 standard
# -Wall: turn on all warnings
CXXFLAGS = -std=c++11 -Wall

# final executable name
TARGET = lab11

# source files
SRCS = main.cpp Matrix.cpp

# object files (compiled from source files)
OBJS = $(SRCS:.cpp=.o)

# default rule: build the target
all: $(TARGET)

# link the object files into the final executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# compile .cpp files into .o (object) files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# clean up build files
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
