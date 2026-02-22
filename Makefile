# Variables
CXX = g++
CXXFLAGS = -Wall -std=c++11
TARGET = converter
OBJ = main.o MyLib.o

# Default rule: builds the executable
all: $(TARGET)

# Link the object files to create the executable
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

# Compile main.cpp to main.o
main.o: main.cpp MyLib.h
	$(CXX) $(CXXFLAGS) -c main.cpp

# Compile MyLib.cpp to MyLib.o
MyLib.o: MyLib.cpp MyLib.h
	$(CXX) $(CXXFLAGS) -c MyLib.cpp

# Remove compiled files to start fresh
# For Windows
clean:
	rm -f *.o converter converter.exe

run: all
	./converter