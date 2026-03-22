CXX = clang++
CXXFLAGS = -std=c++11 -Wall
LDFLAGS = -lrt

all: writer reader

writer: writer.cpp
	$(CXX) $(CXXFLAGS) -o writer writer.cpp $(LDFLAGS)

reader: reader.cpp
	$(CXX) $(CXXFLAGS) -o reader reader.cpp $(LDFLAGS)

clean:
	rm -f writer reader
