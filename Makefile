CXX = g++

CXXFLAGS = -Iinclude -Imiracl-core/cpp

MIRACL = miracl-core/cpp/core.a

SRC = main.cpp src/ecc.cpp src/tra.cpp src/kgc.cpp src/vehicle.cpp src/hash.cpp src/globals.cpp src/aggregate.cpp

TARGET = vauth

all:
	$(CXX) $(SRC) $(MIRACL) $(CXXFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)
